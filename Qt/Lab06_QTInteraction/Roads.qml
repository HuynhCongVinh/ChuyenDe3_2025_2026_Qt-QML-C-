import QtQuick 2.15

Item {
    anchors.fill: parent

    Image {
        source: "qrc:/Lab05_QTBasic/img/icons/Road/road3.svg"
        width: 250
        height: 280
        anchors.centerIn: parent
        anchors.verticalCenterOffset: 35
    }
    Image {
        source: "qrc:/Lab05_QTBasic/img/icons/Road/car.png"
        width: 60
        height: 55
        anchors.centerIn: parent
        anchors.verticalCenterOffset: 80
        anchors.horizontalCenterOffset: 15
    }
    Image {
        source: "qrc:/Lab05_QTBasic/img/icons/Road/ss.svg"
        width: 40
        height: 50
        anchors.left: parent.left
        anchors.leftMargin: 340
        anchors.top: parent.top
        anchors.topMargin: 90
    }
    Image {
        source: "qrc:/Lab05_QTBasic/img/icons/Road/mingcute_steering-wheel-fill.svg"
        width: 50
        height: 50
        anchors.right: parent.right
        anchors.rightMargin: 340
        anchors.top: parent.top
        anchors.topMargin: 90
    }
    Row {
        spacing: 0
        anchors.right: parent.right
        anchors.rightMargin: 400
        anchors.top: parent.top
        anchors.topMargin: 90
        Image {
            source: "qrc:/Lab05_QTBasic/img/icons/Road/mdi_turn-right-bold.svg"
            width: 50
            height: 50
        }
        Text {
            text: "127m"
            font.pixelSize: 16
            color: "white"
        }
    }

}
