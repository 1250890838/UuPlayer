import QtQuick
import app

Item {
    id: root
    required property url imageUrl
    property bool running: false
    Rectangle {
        id: albumContainer
        anchors.fill: parent
        color: "#060606"
        radius: albumContainer.width / 2

        RoundedImage {
            id: albumImage

            RotationAnimation on rotation {
                from: 0
                to: 360
                duration: 60000
                loops: Animation.Infinite
                running: root.running
            }

            transform: Rotation {
                origin.x: albumImage.width / 2
                origin.y: albumImage.height / 2
            }

            anchors.centerIn: parent
            width: parent.width / 4 * 2.7
            height: parent.height / 4 * 2.7
            radius: height / 2

            imageUrl: root.imageUrl
        }
    }
}
