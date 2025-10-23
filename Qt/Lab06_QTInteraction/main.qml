import QtQuick 2.15
import QtQuick.Controls 2.15
import "Common"

Window {
    width: 900
    height: 400
    visible: true
    title: qsTr("Car cluster")

        Icons_left {
            anchors.fill: parent
            z: 2
        }
        Icons_right {
            anchors.fill: parent
            z: 2
        }
        Roads {
            anchors.fill: parent
            z: 2
        }
        //=========================
        Image {
            source: "qrc:/img/Panel.png"
            width: 880
            height: 380
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.topMargin: 15
            anchors.bottomMargin: 20
        }
        Image {
            source: "qrc:/img/Top Bar.png"
            width: 430
            height: 70
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.topMargin: 15
        }
        Image {
            source: "qrc:/img/Speedometer.png"
            width: 320
            height: 320
            anchors.right: parent.right
            anchors.rightMargin: 50
            anchors.top: parent.top
            anchors.topMargin: 70
        }
        Image {
            source: "qrc:/img/Tacometer.png"
            width: 350
            height: 350
            anchors.left: parent.left
            anchors.leftMargin: 35
            anchors.top: parent.top
            anchors.topMargin: 55
        }
        //====================================
        Image {
            source: "qrc:/img/icons/bottom.png"
            width: 430
            height: 60
            anchors.bottom: parent.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottomMargin: 15
        }
        Image {
            source: "qrc:/img/icons/right_w.svg"
            width: 180
            height: 180
            anchors.right: parent.right
            anchors.rightMargin: 30
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
        }
        Image {
            source: "qrc:/img/icons/left_w.svg"
            width: 180
            height: 180
            anchors.left: parent.left
            anchors.leftMargin: 30
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
        }
        Image {
            source: "qrc:/img/icons/desal.svg"
            width: 27
            height: 27
            anchors.right: parent.right
            anchors.rightMargin: 30
            anchors.top: parent.top
            anchors.topMargin: 170
        }
        Image {
            source: "qrc:/img/icons/feaul.svg"
            width: 27
            height: 27
            anchors.left: parent.left
            anchors.leftMargin: 30
            anchors.top: parent.top
            anchors.topMargin: 170
        }
        Row {
            spacing: 5
            anchors.left: parent.left
            anchors.leftMargin: 270
            anchors.top: parent.top
            anchors.topMargin: 38
            Image {
                source: "qrc:/img/icons/cloud.svg"
                width: 27
                height: 27
            }
            Text {
                text: "12*C"
                font.pixelSize: 16
                color: "white"
            }
        }
        Text {
            text: "12:14AM"
            font.pixelSize: 16
            color: "white"
            anchors.right: parent.right
            anchors.rightMargin: 270
            anchors.top: parent.top
            anchors.topMargin: 38
        }
        QIndicator {
            anchors.centerIn: parent
            length: 80
            thickness: 3
            needleColor: "red"
            angle: 0   // góc quay của kim
        }
        QButton {
                id: turnLeftBtn
                anchors.centerIn: parent
                text: "Turn-Left"
                onClicked: console.log("Turn-Left clicked!")
        }
}

