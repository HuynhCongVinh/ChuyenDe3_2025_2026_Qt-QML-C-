#include <Arduino.h>
#include <DHT.h>
#include <EEPROM.h>

// =====================  KHAI BÁO NÚT ==========================
#define BTN1   4
#define BTN2   16
#define BTN3   17
#define BTN4   5
#define BTN5   18
#define BTN6   12
#define BTN7   14
#define BTN8   27
#define BTN9   26
#define BTN10  25

// Nút đặc biệt
#define BTN_MSG   19
#define BTN_CALL  21

// =====================  KHAI BÁO BIẾN TRỞ =====================
#define POT1 32   // SPD1
#define POT2 33   // SPD2
// POT3 bỏ, vì SPD3 dùng DHT22
#define POT4 35   // SPD4

// =====================  DHT22 CHO SPD3 ========================
#define DHTPIN 13
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);
unsigned long lastDhtRead = 0;
const unsigned long DHT_PERIOD = 2000;

// ===================== EEPROM TRẠNG THÁI ======================
// 2 byte cảnh báo + 4 byte ODO + 2 byte ngưỡng nhiệt
const int EEPROM_SIZE      = 10;
const int EEPROM_ADDR_WARN = 0;   // uint16_t warningState
const int EEPROM_ADDR_ODO  = 2;   // uint32_t (odoKm * 10)
const int EEPROM_ADDR_TEMPTH = 6; // uint16_t ngưỡng nhiệt (°C)

uint16_t warningState = 0;        // bit0..bit9 => BTN1..BTN10

// ====== ODO ======
float odoKm = 0.0f;
unsigned long lastOdoMs = 0;
unsigned long lastOdoStoreMs = 0;
uint16_t spd1Percent = 0;         // SPD1 (0..100)

// ====== Ngưỡng nhiệt độ ======
uint16_t tempThreshold = 30;      // mặc định 30°C

// ===================== Biến lưu trạng thái ====================
unsigned long debounceDelay = 50;

bool lastBTN1 = HIGH,  lastBTN2 = HIGH,  lastBTN3 = HIGH,  lastBTN4 = HIGH,  lastBTN5 = HIGH;
bool lastBTN6 = HIGH,  lastBTN7 = HIGH,  lastBTN8 = HIGH,  lastBTN9 = HIGH,  lastBTN10 = HIGH;

unsigned long dbBTN1 = 0, dbBTN2 = 0, dbBTN3 = 0, dbBTN4 = 0, dbBTN5 = 0;
unsigned long dbBTN6 = 0, dbBTN7 = 0, dbBTN8 = 0, dbBTN9 = 0, dbBTN10 = 0;

bool lastMsgState = HIGH;
bool lastCallState = HIGH;
unsigned long lastMsgDebounce = 0;
unsigned long lastCallDebounce = 0;
bool callActive = false;

// ADC
uint16_t lastPot1 = 0, lastPot2 = 0, lastPot4 = 0;
const uint16_t ADC_HYST = 12;
unsigned long lastSend = 0;
const unsigned long SEND_PERIOD = 30;

// ====================== HÀM DEBOUNCE ======================
bool isButtonPressed(int pin, bool &lastState, unsigned long &db) {
    bool reading = digitalRead(pin);

    if (reading != lastState) {
        db = millis();
    }

    if ((millis() - db) > debounceDelay) {
        if (reading == LOW) {
            while (digitalRead(pin) == LOW); // chờ nhả
            lastState = HIGH;
            return true;
        }
    }

    lastState = reading;
    return false;
}

// ====================== EEPROM HỖ TRỢ ======================
void loadWarningState() {
    EEPROM.get(EEPROM_ADDR_WARN, warningState);
    // Nếu EEPROM chưa ghi bao giờ thì thường là 0xFFFF
    if (warningState == 0xFFFF) {
        warningState = 0;
    }
}

void saveWarningState() {
    EEPROM.put(EEPROM_ADDR_WARN, warningState);
    EEPROM.commit();
}

// idx = 0..9 tương ứng BTN1..BTN10
void toggleWarningBit(uint8_t idx) {
    if (idx > 9) return;
    warningState ^= (1u << idx);  // đảo bit
    saveWarningState();
}

// Gửi lại BTN1..BTN10 theo warningState khi khởi động
void restoreWarningsToQt() {
    for (uint8_t i = 0; i < 10; ++i) {
        if (warningState & (1u << i)) {
            Serial.printf("BTN%d\n", i + 1);
            delay(10); // nghỉ nhẹ
        }
    }
}

// ===== ODO EEPROM =====
void loadOdo() {
    uint32_t raw = 0;
    EEPROM.get(EEPROM_ADDR_ODO, raw);
    if (raw == 0xFFFFFFFF) {
        odoKm = 0.0f;
    } else {
        odoKm = raw / 10.0f;   // mình lưu *10
    }
}

void saveOdo() {
    uint32_t raw = (uint32_t)(odoKm * 10.0f);   // 1 số lẻ km
    EEPROM.put(EEPROM_ADDR_ODO, raw);
    EEPROM.commit();
}

// ===== NHIỆT ĐỘ NGƯỠNG EEPROM =====
void loadTempThreshold() {
    EEPROM.get(EEPROM_ADDR_TEMPTH, tempThreshold);
    // nếu chưa ghi hoặc giá trị lạ -> dùng mặc định 30°C
    if (tempThreshold == 0xFFFF || tempThreshold == 0 || tempThreshold > 80) {
        tempThreshold = 30;
    }
}

void saveTempThreshold() {
    EEPROM.put(EEPROM_ADDR_TEMPTH, tempThreshold);
    EEPROM.commit();
}

// ===== TÍNH ODO THEO THỜI GIAN =====
void updateOdo() {
    unsigned long now = millis();
    if (lastOdoMs == 0) {
        lastOdoMs = now;
        return;
    }
    unsigned long dt = now - lastOdoMs;
    lastOdoMs = now;

    // SPD1: 0..100% -> 0..220 km/h
    float vKmh = (spd1Percent / 100.0f) * 220.0f;
    float deltaKm = vKmh * (dt / 3600000.0f);   // v * (ms -> giờ)
    odoKm += deltaKm;

    // Cứ 1s lưu & gửi một lần cho Qt
    if (now - lastOdoStoreMs >= 1000) {
        saveOdo();
        Serial.print("ODO:");
        Serial.println(odoKm, 1);  // 1 số lẻ
        lastOdoStoreMs = now;
    }
}

// ====================== XỬ LÝ LỆNH TỪ QT ======================
void handleSerialCommand() {
    static String cmdLine;
    while (Serial.available()) {
        char c = Serial.read();
        if (c == '\n' || c == '\r') {
            if (cmdLine.length() > 0) {
                if (cmdLine == "ODO_RESET") {
                    odoKm = 0;
                    saveOdo();
                    Serial.println("ODO:0.0");
                }
                else if (cmdLine.startsWith("SET_TH:")) {
                    int v = cmdLine.substring(7).toInt();  // sau "SET_TH:"
                    if (v >= 0 && v <= 80) {
                        tempThreshold = (uint16_t)v;
                        saveTempThreshold();
                        Serial.print("TEMP_TH_OK:");
                        Serial.println(tempThreshold);
                    } else {
                        Serial.println("TEMP_TH_ERR");
                    }
                }

                cmdLine = "";
            }
        } else {
            cmdLine += c;
        }
    }
}

// ====================== SETUP =========================
void setup() {
    Serial.begin(115200);
    delay(200);

    // Nút
    pinMode(BTN1, INPUT_PULLUP);
    pinMode(BTN2, INPUT_PULLUP);
    pinMode(BTN3, INPUT_PULLUP);
    pinMode(BTN4, INPUT_PULLUP);
    pinMode(BTN5, INPUT_PULLUP);
    pinMode(BTN6, INPUT_PULLUP);
    pinMode(BTN7, INPUT_PULLUP);
    pinMode(BTN8, INPUT_PULLUP);
    pinMode(BTN9, INPUT_PULLUP);
    pinMode(BTN10, INPUT_PULLUP);

    pinMode(BTN_MSG, INPUT_PULLUP);
    pinMode(BTN_CALL, INPUT_PULLUP);

    // ADC
    analogReadResolution(12);
    analogSetPinAttenuation(POT1, ADC_11db);
    analogSetPinAttenuation(POT2, ADC_11db);
    analogSetPinAttenuation(POT4, ADC_11db);

    // DHT
    dht.begin();

    // EEPROM
    EEPROM.begin(EEPROM_SIZE);
    loadWarningState();
    loadOdo();
    loadTempThreshold();

    Serial.println("ESP32 Ready...");

    // In ODO hiện tại cho Qt biết
    Serial.print("ODO:");
    Serial.println(odoKm, 1);

    // Khôi phục trạng thái cảnh báo sau reset ESP32
    restoreWarningsToQt();
}

// ====================== LOOP ==========================
void loop() {

    // Xử lý lệnh từ Qt (VD: ODO_RESET, SET_TH:xx)
    handleSerialCommand();

    // Cập nhật ODO theo SPD1
    updateOdo();

    // ======= 10 NÚT THƯỜNG (có lưu EEPROM) =======
    if (isButtonPressed(BTN1,  lastBTN1,  dbBTN1))  {
        Serial.println("BTN1");
        toggleWarningBit(0);
    }
    if (isButtonPressed(BTN2,  lastBTN2,  dbBTN2))  {
        Serial.println("BTN2");
        toggleWarningBit(1);
    }
    if (isButtonPressed(BTN3,  lastBTN3,  dbBTN3))  {
        Serial.println("BTN3");
        toggleWarningBit(2);
    }
    if (isButtonPressed(BTN4,  lastBTN4,  dbBTN4))  {
        Serial.println("BTN4");
        toggleWarningBit(3);
    }
    if (isButtonPressed(BTN5,  lastBTN5,  dbBTN5))  {
        Serial.println("BTN5");
        toggleWarningBit(4);
    }
    if (isButtonPressed(BTN6,  lastBTN6,  dbBTN6))  {
        Serial.println("BTN6");
        toggleWarningBit(5);
    }
    if (isButtonPressed(BTN7,  lastBTN7,  dbBTN7))  {
        Serial.println("BTN7");
        toggleWarningBit(6);
    }
    if (isButtonPressed(BTN8,  lastBTN8,  dbBTN8))  {
        Serial.println("BTN8");
        toggleWarningBit(7);
    }
    if (isButtonPressed(BTN9,  lastBTN9,  dbBTN9))  {
        Serial.println("BTN9");
        toggleWarningBit(8);
    }
    if (isButtonPressed(BTN10, lastBTN10, dbBTN10)) {
        Serial.println("BTN10");
        toggleWarningBit(9);
    }

    // ======= MSG BUTTON =======
    if (isButtonPressed(BTN_MSG, lastMsgState, lastMsgDebounce)) {
        Serial.println("MSG:Tin nhan tu ESP32");
    }

    // ======= CALL BUTTON =======
    if (isButtonPressed(BTN_CALL, lastCallState, lastCallDebounce)) {
        if (!callActive) {
            Serial.println("CALL_INCOMING:Huynh Cong Vinh");
            callActive = true;
        } else {
            Serial.println("CALL_END");
            callActive = false;
        }
    }

    // ======= SPD1 / SPD2 / SPD4 từ biến trở + SPD3 từ DHT22 =======
    if (millis() - lastSend >= SEND_PERIOD) {
        lastSend = millis();

        // POT1 -> SPD1
        uint16_t p1 = analogRead(POT1);
        if (abs((int)p1 - (int)lastPot1) > ADC_HYST) {
            lastPot1 = p1;
            uint16_t spd1 = (uint16_t)((uint32_t)p1 * 100 / 4095);
            if (spd1 > 100) spd1 = 100;
            spd1Percent = spd1;            // CẬP NHẬT CHO ODO
            Serial.printf("SPD1:%u\n", spd1);
        }

        // POT2 -> SPD2
        uint16_t p2 = analogRead(POT2);
        if (abs((int)p2 - (int)lastPot2) > ADC_HYST) {
            lastPot2 = p2;
            uint16_t spd2 = (uint16_t)((uint32_t)p2 * 100 / 4095);
            if (spd2 > 100) spd2 = 100;
            Serial.printf("SPD2:%u\n", spd2);
        }

        // DHT22 -> SPD3 (nhiệt độ °C) + HOT:1/0
        if (millis() - lastDhtRead >= DHT_PERIOD) {
            lastDhtRead = millis();
            float t = dht.readTemperature();
            if (!isnan(t)) {
                int tempInt = (int)round(t);
                Serial.printf("SPD3:%d\n", tempInt);

                // ====== GỬI CẢNH BÁO NHIỆT ĐỘ ======
                static bool lastHot = false;
                bool hot = (tempInt > (int)tempThreshold);
                if (hot != lastHot) {
                    Serial.println(hot ? "HOT:1" : "HOT:0");
                    lastHot = hot;
                }
            }
        }

        // POT4 -> SPD4
        uint16_t p4 = analogRead(POT4);
        if (abs((int)p4 - (int)lastPot4) > ADC_HYST) {
            lastPot4 = p4;
            uint16_t spd4 = (uint16_t)((uint32_t)p4 * 100 / 4095);
            if (spd4 > 100) spd4 = 100;
            Serial.printf("SPD4:%u\n", spd4);
        }
    }
}
