import QtQuick 2.15

Rectangle {
    id: btn
    width: 100
    height: 50
    radius: 10
    color: "#FFA500" // orange
    property string textButton: "ADD"

    signal clicked()

    Text {
        anchors.centerIn: parent
        text: btn.textButton
        color: "black"
        font.pixelSize: 20
        font.bold: true
    }

    MouseArea {
        anchors.fill: parent
        onClicked: btn.clicked()
        hoverEnabled: true
        onEntered: btn.color = "#FFB733"
        onExited: btn.color = "#FFA500"
    }
}
