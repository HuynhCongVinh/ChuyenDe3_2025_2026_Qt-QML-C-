import QtQuick 2.15

Rectangle {
    id: root
    width: 100
    height: 40
    radius: 10
    color: pressed ? "#468CCF" : (hovered ? "#5FA9E6" : "#66A9E6")
    border.color: "#2F6690"
    border.width: 1

    // Các thuộc tính có thể chỉnh từ bên ngoài
    property alias text: label.text
    property color textColor: "white"
    property bool pressed: false
    property bool hovered: false
    signal clicked()

    // Hiệu ứng hover và click
    MouseArea {
        anchors.fill: parent
        hoverEnabled: true

        onPressed: root.pressed = true
        onReleased: {
            root.pressed = false
            root.clicked()
        }
        onEntered: root.hovered = true
        onExited: {
            root.hovered = false
            root.pressed = false
        }
    }

    // Chữ hiển thị trên nút
    Text {
        id: label
        text: "Button"
        anchors.centerIn: parent
        color: root.textColor
        font.pixelSize: 14
        font.bold: true
    }
}
