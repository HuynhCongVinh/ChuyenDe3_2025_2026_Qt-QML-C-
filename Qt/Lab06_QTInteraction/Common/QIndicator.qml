import QtQuick 2.15

Item {
    id: root
    width: 100
    height: 100

    // 🔧 Thuộc tính
    property color needleColor: "red"
    property real angle: 0        // Góc quay (độ)
    property real length: 100      // Chiều dài kim
    property real thickness: 6    // Độ dày kim

    Item {
            id: speedGauge
            x: 455; y: 95
            width: 300; height: 300

            Rectangle {
                id: speedNeedle
                width: 4; height: 70; radius: 2
                color: "red"
                anchors.centerIn: parent
                antialiasing: true
                transform: Rotation {
                    id: speedRotation
                    origin.x: 2
                    origin.y: 70
                    angle: -120
                }
            }

            Text {
                id: speedValue
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 10
                text: sliderSpeed.value.toFixed(0)
                color: "white"
                font.pixelSize: 20
            }
        }
    // 💡 Kim đồng hồ
    Rectangle {
        id: needle
        width: root.length
        height: root.thickness
        color: root.needleColor
        radius: 100

        // Gắn đầu phải (end) của kim vào tâm parent
        x: parent.width / 2 - width
        y: parent.height / 2 - height / 2

        // Quay quanh đầu phải
        transform: Rotation {
            origin.x: needle.width
            origin.y: needle.height / 2
            angle: root.angle
        }
    }

    // ⚪ Tâm trục kim (ở đầu phải)
    Rectangle {
        width: 20
        height: 20
        radius: 10
        color: "gray"
        anchors.centerIn: parent
    }
}
