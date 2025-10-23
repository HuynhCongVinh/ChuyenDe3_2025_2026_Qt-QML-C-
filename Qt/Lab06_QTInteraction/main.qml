import QtQuick 2.15
import QtQuick.Controls 2.15
import "Common"

import QtQuick 2.15
import QtQuick.Window 2.15

Window {
    width: 200
    height: 200
    visible: true
    color: "black"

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

