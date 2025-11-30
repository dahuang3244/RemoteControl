import QtQuick
import QtQuick.Controls

Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Remote Control Client")

    Text {
        anchors.centerIn: parent
        text: "Hello, Remote Control!"
        font.pixelSize: 24
    }
}
