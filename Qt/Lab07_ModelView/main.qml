pragma ComponentBehavior: Bound

import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15

import "Common"

Window {
    id: mainWindow
    visible: true
    width: 900
    height: 600
    title: "KTCK"

    // --- Tạm mặc định theme Light ---
    property bool isLight: themeManager.isLight
    property color textColor: "orange"

    // --- Hình nền chính ---
    Image {
        id: bgImage
        anchors.fill: parent
        source: mainWindow.isLight ? "qrc:/Img/lightBg.png" : "qrc:/Img/darkBg.png"
        fillMode: Image.PreserveAspectCrop
    }

    // --- Thanh top ---
    Image {
        id: topBar
        source: mainWindow.isLight ? "qrc:/Img/top_light.png" : "qrc:/Img/top_dark.png"
        width: parent.width
        height: 60
        anchors.top: parent.top
        fillMode: Image.Stretch
    }

    // --- Icon Bluetooth ---
    Image {
        id: iconBlt
        source: mainWindow.isLight ? "qrc:/Img/iconBltBlack.png" : "qrc:/Img/iconBltWhite.png"
        width: 45
        height: 45
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.top: parent.top
        anchors.topMargin: 5
    }

    // --- Khối chứa phần điều khiển ---
    Column {
        id: controlColumn
        spacing: 10
        anchors.top: topBar.bottom
        anchors.topMargin: 10
        anchors.horizontalCenter: parent.horizontalCenter

        // ============ DÒNG TRÊN: Theme switcher ============
        Row {
            id: themeSwitch
            spacing: 8
            anchors.horizontalCenter: parent.horizontalCenter

            Text {
                text: "THEME:"
                color: mainWindow.textColor
                font.pixelSize: 20
                verticalAlignment: Text.AlignVCenter
            }

            Text {
                text: "LIGHT"
                color: mainWindow.textColor
                font.pixelSize: 20
                verticalAlignment: Text.AlignVCenter
            }

            QToggleButton {
                id: toggleTheme
                colorButton: "orange"
                widthBtn: 60
                heightBtn: 24
                onToggled: (state) => {
                               console.log("Theme changed:", state ? "Dark" : "Light")
                               mainWindow.isLight = !state
                           }
            }

            Text {
                text: "DARK"
                color: mainWindow.textColor
                font.pixelSize: 20
                verticalAlignment: Text.AlignVCenter
            }
        }

        // ============ DÒNG DƯỚI: Nhập MAC / Name / ADD ============
        Row {
            id: controlRow
            spacing: 15
            anchors.horizontalCenter: parent.horizontalCenter

            // Label MAC
            Text {
                text: "MAC:"
                color: mainWindow.textColor
                font.pixelSize: 24
                verticalAlignment: Text.AlignVCenter
            }

            // Input MAC
            QTextBox {
                id: macBox
                widthBox: 220
                heighthBox: 35
                colorBox: "#FFFFFF"
                colorText: mainWindow.textColor
            }

            // Label Name
            Text {
                text: "Name:"
                color: mainWindow.textColor
                font.pixelSize: 24
                verticalAlignment: Text.AlignVCenter
            }

            // Input Name
            QTextBox {
                id: nameBox
                widthBox: 220
                heighthBox: 35
                colorBox: "#FFFFFF"
                colorText: mainWindow.textColor
            }

            // Button ADD
            QButton {
                id: addButton
                textButton: "ADD"
                width: 70
                height: 35
                onClicked: {
                    console.log("qml: MAC:", macBox.text, "Name:", nameBox.text)
                    if (macBox.text !== "" && nameBox.text !== "") {
                        deviceModel.addDevice(macBox.text, nameBox.text)

                    } else {
                        console.log("⚠️ Không thêm: MAC hoặc Name trống")
                    }
                }
            }
        }
    }

    // --- Vùng hiển thị danh sách (ListView) ---
    Rectangle {
        id: listViewBox
        anchors.top: controlColumn.bottom
        anchors.topMargin: 10
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 30
        color: "#00000000"
        border.width: 1.5
        border.color: "#FFFFFF"
        radius: 12

        ListView {
            id: deviceListView
            anchors.fill: parent
            anchors.margins: 12
            model: deviceModel            // model C++ đăng ký trong main.cpp
            clip: true
            spacing: 8

            // Delegate dùng QDelegateBox bạn đã chuẩn bị
            delegate: QDelegateBox {
                required property int index
                required property string mac
                required property string name
                // set kích thước và màu sắc tuỳ ý
                widthBox: deviceListView.width - 24
                widthBoxItem1: 40
                widthBoxItem2: 170
                widthBoxItem3: deviceListView.width - 24 - 400
                heightBox: 40
                colorBorderBox: "#FFFFFF"
                colorText: mainWindow.textColor
                fontSize: 26
                // QDelegateBox property names: textIndex, textMacID, textNameDevice
                // deviceModel cung cấp role "mac" và "name", còn "index" là index trong ListView
                textIndex: (index + 1).toString()
                textMacID: mac
                textNameDevice: name
            }

            // Optional: hiển thị khi rỗng
            Text {
                visible: deviceListView.count === 0
                text: "No devices yet"
                color: mainWindow.textColor
                anchors.centerIn: parent
            }
        }
    }
}
