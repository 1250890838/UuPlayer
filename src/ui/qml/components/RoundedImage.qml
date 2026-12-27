import QtQuick
import QtQuick.Controls
import QtQuick.Effects

Item {
    id: root

    required property url imageUrl
    property alias radius: mask.radius
    property alias topLeftRadius: mask.topLeftRadius
    property alias topRightRadius: mask.topRightRadius
    property alias bottomLeftRadius: mask.bottomLeftRadius
    property alias bottomRightRadius: mask.bottomRightRadius

    BusyIndicator {
        id: busyIndicator
        visible: image.status == Image.Loading
        anchors.fill: parent
        running: visible
    }

    Image {
        id: image
        visible: false
        anchors.fill: parent
        source: root.imageUrl
        sourceSize: Qt.size(root.width,root.height)
        asynchronous: true
    }

    Rectangle {
        id: mask
        width: image.width
        height: image.height
        layer.enabled: true
        layer.smooth: true
        visible: false
        color: "black"
    }

    MultiEffect {
        source: image
        anchors.fill: image
        maskEnabled: true
        maskSource: mask
    }

}
