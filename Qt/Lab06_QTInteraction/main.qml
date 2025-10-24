import QtQuick 2.15
import QtQuick.Controls 2.15
import "Common"

Window {
    width: 900
    height: 600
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

    //=========================
    Rectangle {
        id: cluster
        width: 900
        height: 400
        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter
        Image {
            source: "qrc:/Lab05_QTBasic/img/Panel.png"
            width: 880
            height: 380
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.topMargin: 15
            anchors.bottomMargin: 20
        }
        Roads {
            anchors.fill: parent
            z: 2
        }
        //=======================
        Image {
            source: "qrc:/Lab05_QTBasic/img/icons/bottom.png"
            width: 430
            height: 60
            anchors.bottom: parent.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottomMargin: 15
        }
        Image {
            source: "qrc:/Lab05_QTBasic/img/icons/right_w.svg"
            width: 180
            height: 180
            anchors.right: parent.right
            anchors.rightMargin: 30
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
        }
        Image {
            source: "qrc:/Lab05_QTBasic/img/icons/left_w.svg"
            width: 180
            height: 180
            anchors.left: parent.left
            anchors.leftMargin: 30
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
        }
        Image {
            source: "qrc:/Lab05_QTBasic/img/icons/desal.svg"
            width: 27
            height: 27
            anchors.right: parent.right
            anchors.rightMargin: 30
            anchors.top: parent.top
            anchors.topMargin: 170
        }
        Image {
            source: "qrc:/Lab05_QTBasic/img/icons/feaul.svg"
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
                source: "qrc:/Lab05_QTBasic/img/icons/cloud.svg"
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
    }

    Image {
        source: "qrc:/Lab05_QTBasic/img/Top Bar.png"
        width: 430
        height: 70
        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.topMargin: 15
    }
    Image {
        source: "qrc:/Lab05_QTBasic/img/Speedometer.png"
        width: 320
        height: 320
        anchors.right: parent.right
        anchors.rightMargin: 50
        anchors.top: parent.top
        anchors.topMargin: 70

        QIndicator {
            id: speedNeedle
            anchors.centerIn: parent    // Căn giữa ảnh đồng hồ
            length: 110                 // Chiều dài kim (vừa khít vòng tròn)
            thickness: 4                // Độ dày kim
            needleColor: "red"          // Màu kim
            angle: needleSpeedCtrl.angle                 // Góc ban đầu (bạn có thể chỉnh sau)
        }
    }
    Image {
        source: "qrc:/Lab05_QTBasic/img/Tacometer.png"
        width: 350
        height: 350
        anchors.left: parent.left
        anchors.leftMargin: 35
        anchors.top: parent.top
        anchors.topMargin: 55

        QIndicator {
            id: tacoNeedle
            anchors.centerIn: parent    // Căn giữa ảnh đồng hồ
            length: 110                 // Chiều dài kim (vừa khít vòng tròn)
            thickness: 4                // Độ dày kim
            needleColor: "red"          // Màu kim
            angle: needleTacoCtrl.angle                // Góc ban đầu (bạn có thể chỉnh sau)
        }
    }
    //====================================
    // --- Thanh trượt TACHO ---
    QSlider {
        id: tachoSlider
        widthProgressBar: 250
        heightProgressBar: 10
        sizePoint: 18
        colorBackground: "#404040"
        colorTimeLine: "#00BCD4"
        colorPoint: "orange"

        anchors.top: cluster.bottom
        anchors.topMargin: 40
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.horizontalCenterOffset: -150

        onPositionChanged: {
            // Tính giá trị thực theo phần trăm chiều rộng
            let value = (positionPoint / widthProgressBar) * 200
            console.log("Tacho value:", value.toFixed(1))
            needleTacoCtrl.updateFromSlider(value)   // Gửi C++ xử lý
        }
    }

    Text {
        text: "Tacho"
        color: "black"
        font.pixelSize: 16
        anchors.bottom: tachoSlider.top
        anchors.bottomMargin: 5
        anchors.horizontalCenter: tachoSlider.horizontalCenter
    }

    // --- Thanh trượt SPEED ---
    QSlider {
        id: speedSlider
        widthProgressBar: 250
        heightProgressBar: 10
        sizePoint: 18
        colorBackground: "#404040"
        colorTimeLine: "#00BCD4"
        colorPoint: "orange"

        anchors.top: cluster.bottom
        anchors.topMargin: 40
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.horizontalCenterOffset: 150

        onPositionChanged: {
            // Tính giá trị thực theo phần trăm chiều rộng
            let value = (positionPoint / widthProgressBar) * 200
            console.log("Speed value:", value.toFixed(1))
            needleSpeedCtrl.updateFromSlider(value)   // Gửi C++ xử lý
        }
    }

    Text {
        text: "Speed"
        color: "black"
        font.pixelSize: 16
        anchors.bottom: speedSlider.top
        anchors.bottomMargin: 5
        anchors.horizontalCenter: speedSlider.horizontalCenter
    }

    // --- Hàng nút điều khiển ---
    Row {
        id: controlButtons
        spacing: 15
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 40

        QButton {
            id: btnLeft
            text: "Turn-Left"
            onClicked: buttonCtrl.toggleTurnLeft()
            color: buttonCtrl.turnLeft ? "#22aa22" : "#468CCF"
        }

        QButton { text: "Turn-Right" }
        QButton { text: "Hi-Beam" }
        QButton { text: "Engine Oil" }
        QButton { text: "Battery" }
    }
}

