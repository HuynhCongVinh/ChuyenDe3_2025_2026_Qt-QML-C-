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
                    console.log("MAC:", macBox.text, "Name:", nameBox.text)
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

        Text {
            anchors.centerIn: parent
            text: "Device List (Coming Soon)"
            color: mainWindow.textColor
            font.pixelSize: 20
        }
    }
}
