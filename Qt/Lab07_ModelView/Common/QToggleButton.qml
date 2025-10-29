import QtQuick 2.15

Item {
    id: rootItem
    width: widthBtn
    height: heightBtn

    property int widthBtn: 64
    property int heightBtn: 34
    property color colorButton: "#FFFFFF"
    property bool statusBtn: false

    signal toggled(bool state)

    Rectangle{
        id: bgBtn
        anchors.fill: rootItem
        radius: height/2
        color: "transparent"
        border.width: 1
        border.color: rootItem.colorButton

        Rectangle{
            id: pointBtn
            width: 30
            height: 30
            color: rootItem.colorButton
            anchors.verticalCenter: bgBtn.verticalCenter
            radius: height/2
            // x: 2
            x: rootItem.statusBtn ? (bgBtn.width - width - 2) : 2

            MouseArea{
                anchors.fill: parent
                onClicked:{
                    rootItem.statusBtn = !rootItem.statusBtn
                    rootItem.toggled(rootItem.statusBtn)  // 🔥 phát signal ra ngoài
                    console.log("CLICK, status =", rootItem.statusBtn)
                }
            }
        }
    }
}
