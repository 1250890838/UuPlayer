import QtQuick

Item {
    id: root

    property string text: ""
    property url icon
    property url hoveredIcon: icon
    property real iconWidth: 0
    property real iconHeight: 0
    property real iconSize: 16
    property real iconRadius: root.hasText ? 0 : root.radius

    property color textColor: "black"
    property bool textBold: false
    property real textPointSize: 8
    property int textWeight: Font.Normal

    property color backgroundColor: "transparent"
    property color hoveredBackgroundColor: "transparent"
    property color backgroundHoveredColor: hoveredBackgroundColor
    property color borderColor: "transparent"
    property real borderWidth: 0
    property real radius: 0
    property real margins: 0
    property real spacing: 5
    property int cursorShape: Qt.PointingHandCursor
    property int horizontalAlignment: Qt.AlignHCenter
    property int verticalAlignment: Qt.AlignVCenter

    readonly property bool hasIcon: root.icon.toString() !== ""
    readonly property bool hasText: root.text.length > 0
    readonly property bool containsMouse: mouseArea.containsMouse

    readonly property real baseIconWidth: root.iconWidth > 0 ? root.iconWidth : root.iconSize
    readonly property real baseIconHeight: {
        if (root.iconHeight > 0)
            return root.iconHeight
        if (root.iconWidth > 0)
            return root.iconWidth
        return root.iconSize
    }
    readonly property real contentWidth: {
        let width = 0
        if (root.hasIcon)
            width += root.baseIconWidth
        if (root.hasIcon && root.hasText)
            width += root.spacing
        if (root.hasText)
            width += label.implicitWidth
        return width
    }
    readonly property real contentHeight: Math.max(root.hasIcon
                                                   ? root.baseIconHeight : 0,
                                                   root.hasText ? label.implicitHeight : 0)

    readonly property real effectiveIconWidth: {
        if (root.iconWidth > 0)
            return root.iconWidth
        if (!root.hasText)
            return Math.max(0, root.width - 2 * root.margins)
        if (root.iconHeight > 0)
            return root.iconHeight
        return root.iconSize
    }
    readonly property real effectiveIconHeight: {
        if (root.iconHeight > 0)
            return root.iconHeight
        if (!root.hasText)
            return Math.max(0, root.height - 2 * root.margins)
        if (root.iconWidth > 0)
            return root.iconWidth
        return root.iconSize
    }

    implicitWidth: contentWidth + 2 * margins
    implicitHeight: contentHeight + 2 * margins

    signal clicked
    signal pressed
    signal released

    Rectangle {
        id: background
        anchors.fill: parent
        color: mouseArea.containsMouse ? root.backgroundHoveredColor : root.backgroundColor
        radius: root.radius
        border.color: root.borderColor
        border.width: root.borderWidth
    }

    Row {
        id: contentRow
        spacing: root.spacing
        x: {
            if (root.horizontalAlignment & Qt.AlignLeft)
                return root.margins
            if (root.horizontalAlignment & Qt.AlignRight)
                return root.width - root.margins - contentRow.width
            return (root.width - contentRow.width) / 2
        }
        y: {
            if (root.verticalAlignment & Qt.AlignTop)
                return root.margins
            if (root.verticalAlignment & Qt.AlignBottom)
                return root.height - root.margins - contentRow.height
            return (root.height - contentRow.height) / 2
        }

        RoundedImage {
            id: iconItem
            visible: root.hasIcon
            width: root.effectiveIconWidth
            height: root.effectiveIconHeight
            radius: root.iconRadius
            imageUrl: mouseArea.containsMouse
                      && root.hoveredIcon.toString() !== "" ? root.hoveredIcon : root.icon
            anchors.verticalCenter: parent.verticalCenter
        }

        Text {
            id: label
            visible: root.hasText
            text: root.text
            color: root.textColor
            font {
                bold: root.textBold
                pointSize: root.textPointSize
                weight: root.textWeight
            }
            anchors.verticalCenter: parent.verticalCenter
        }
    }

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: root.cursorShape
        onClicked: root.clicked()
        onPressed: root.pressed()
        onReleased: root.released()
    }
}
