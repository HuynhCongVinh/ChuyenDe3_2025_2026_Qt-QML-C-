import QtQuick 2.15

Item {
    id: rootItem
    width: widthBox
    height: heighthBox
    property int widthBox: 100
    property int heighthBox: 50
    property color colorBox: "#FFFFFF"
    property color colorText: "#FFFFFF"
    property string text: txtInput.text

    Rectangle{
        id: bgTB
        anchors.fill: parent
        color: "transparent"
        border.width: 1
        border.color: rootItem.colorBox
        radius: 5
        clip: true

        TextInput{
            id: txtInput
            anchors.fill: bgTB
            anchors.left: bgTB.left
            anchors.top: bgTB.top
            anchors.topMargin: 5
            anchors.leftMargin: 10
            font.pixelSize: 30
            anchors.verticalCenter: bgTB.verticalCenter
            color: rootItem.colorText
        }
    }
}
