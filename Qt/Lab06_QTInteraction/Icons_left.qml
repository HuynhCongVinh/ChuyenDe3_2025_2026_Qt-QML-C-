import QtQuick 2.15

Item {
    anchors.fill: parent

    Image {
        source: "qrc:/Lab05_QTBasic/img/icons/icons-left/mdi_car-tire-alert.svg"
        width: 27
        height: 27
        anchors.left: parent.left
        anchors.leftMargin: 70
        anchors.top: parent.top
        anchors.topMargin: 115
    }
    Image {
        source: "qrc:/Lab05_QTBasic/img/icons/icons-left/mdi_oil.svg"
        width: 27
        height: 27
        anchors.left: parent.left
        anchors.leftMargin: 100
        anchors.top: parent.top
        anchors.topMargin: 95
    }
    Image {
        source: "qrc:/Lab05_QTBasic/img/icons/icons-left/ph_engine-bold.svg"
        width: 27
        height: 27
        anchors.left: parent.left
        anchors.leftMargin: 130
        anchors.top: parent.top
        anchors.topMargin: 75
    }
    Image {
        source: "qrc:/Lab05_QTBasic/img/icons/icons-left/mdi_car-battery.svg"
        width: 27
        height: 27
        anchors.left: parent.left
        anchors.leftMargin: 160
        anchors.top: parent.top
        anchors.topMargin: 62
    }
    Image {
        source: "qrc:/Lab05_QTBasic/img/icons/icons-left/mdi_car-handbrake.svg"
        width: 27
        height: 27
        anchors.left: parent.left
        anchors.leftMargin: 190
        anchors.top: parent.top
        anchors.topMargin: 50
    }
    Image {
        id: iconTurnLeft
        source: "qrc:/Lab05_QTBasic/img/icons/icons-left/icon-park-solid_right-two.svg"
        width: 27
        height: 27
        anchors.left: parent.left
        anchors.leftMargin: 220
        anchors.top: parent.top
        anchors.topMargin: 38

        Timer {
            id: blinkTimerLeft
            interval: 400
            repeat: true
            running: false
            onTriggered: {
                var src = String(iconTurnLeft.source)   // ép kiểu sang string
                    if (src.indexOf("checked") !== -1) {
                        iconTurnLeft.source = "qrc:/Lab05_QTBasic/img/icons/icons-left/icon-park-solid_right-two.svg"
                    } else {
                        iconTurnLeft.source = "qrc:/Lab05_QTBasic/img/icons/icons-left-checked/icon-park-solid_right-two.svg"
                    }
            }
        }

        // Lắng nghe signal turnLeftChanged từ C++
        Connections {
            target: buttonCtrl
            onTurnLeftChanged: {
                if (buttonCtrl.turnLeft) {
                    blinkTimerLeft.start()
                } else {
                    blinkTimerLeft.stop()
                    iconTurnLeft.source = "qrc:/Lab05_QTBasic/img/icons/icons-left/icon-park-solid_right-two.svg"
                }
            }
        }
    }

}
