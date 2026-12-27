import QtQuick.Controls
import QtQuick.Layouts
import QtQuick
import app
import QWindowKit 1.0

Item {
    id: root
    implicitHeight: 70
    Pane {
        id: container
        anchors.fill: parent
        padding: 0
        background: Rectangle {
            id: background
            gradient: Gradient {
                GradientStop {
                    position: 0
                    color: ThemeManager.titlebarRightGradientStops[0]
                }
                GradientStop {
                    position: 1
                    color: ThemeManager.titlebarRightGradientStops[1]
                }
            }
            MouseArea {
                anchors.fill: parent
                onClicked: forceActiveFocus()
            }
        }
        RowLayout {
            anchors.fill: parent
            spacing: 15
            Rectangle {
                Layout.preferredWidth: 205
                Layout.fillHeight: true
                Layout.alignment: Qt.AlignLeft
                gradient: Gradient {
                    GradientStop {
                        position: 0
                        color: ThemeManager.titlebarLeftGradientStops[0]
                    }
                    GradientStop {
                        position: 1
                        color: ThemeManager.titlebarLeftGradientStops[1]
                    }
                }
                Row {
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 10
                    Item {
                        id: spacing
                        width: 20
                        height: 1
                    }
                    IconLabel {
                        width: 32
                        height: 32
                        icon: Icons.appIcon
                    }
                    Text {
                        id: title
                        text: "网易云音乐"
                        anchors.verticalCenter: parent.verticalCenter
                        font.pointSize: 13.5
                        font.letterSpacing: 2
                    }
                }
            }
            Item {
                id: spring
                Layout.fillWidth: true
                Layout.fillHeight: true
            }

            TextIconButton {
                id: loginButton
                icon: Icons.defaultUserProfileIcon
                iconWidth: 32
                iconHeight: 32
                text: "未登录"
                onClicked: {
                    let loginWindow = Qt.createComponent("LoginWindow.qml")
                    let incubator = loginWindow.incubateObject(
                            null, {//    "dim": false
                            }, Qt.Asynchronous)
                    incubator.onStatusChanged = function (status) {
                         if (status === Component.Ready) {
                             let dialog = incubator.object
                         } else if(status === Component.Error){
                            console.error("LoginWindow.qml can't created!")
                         }
                    }
                }
                Component.onCompleted: windowAgent.setHitTestVisible(this)
            }

            IconButton {
                id: skinButton
                Layout.alignment: Qt.AlignRight
                icon: Icons.skinIcon
                implicitHeight: 16
                implicitWidth: 16
                hoveredIcon: Icons.skinIcon
                cursorShape: Qt.PointingHandCursor
                onClicked: {
                    stackView.replace(
                                Qt.createComponent(
                                    "../stackPages/skinPage/SkinPage.qml"))
                }
                Component.onCompleted: windowAgent.setHitTestVisible(this)
            }

            IconButton {
                id: minButton
                Layout.alignment: Qt.AlignRight
                implicitHeight: 16
                implicitWidth: 16
                icon: Icons.minimizeIcon
                hoveredIcon: Icons.minimizeIcon
                onClicked: window.showMinimized()
                Component.onCompleted: windowAgent.setSystemButton(
                                           WindowAgent.Minimize, minButton)
            }
            IconButton {
                id: maxButton
                Layout.alignment: Qt.AlignRight
                implicitHeight: 16
                implicitWidth: 16
                icon: window.visibility
                      === Window.Maximized ? Icons.normalizeIcon : Icons.maximizeIcon
                hoveredIcon: this.checked ? Icons.normalizeIcon : Icons.maximizeIcon
                Component.onCompleted: windowAgent.setSystemButton(
                                           WindowAgent.Maximize, maxButton)
                onClicked: {
                    if (window.visibility === Window.Maximized) {
                        window.showNormal()
                    } else {
                        window.showMaximized()
                    }
                }
            }
            IconButton {
                id: closeButton
                Layout.alignment: Qt.AlignRight
                Layout.rightMargin: 42
                implicitHeight: 16
                implicitWidth: 16
                icon: Icons.closeIcon
                hoveredIcon: Icons.closeIcon
                Component.onCompleted: windowAgent.setSystemButton(
                                           WindowAgent.Close, closeButton)
                onClicked: window.close()
            }
        }
    }

    Component.onCompleted: windowAgent.setTitleBar(this)
}
