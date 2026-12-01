import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtWebEngine

ApplicationWindow {
    id: window
    width: 1280
    height: 800
    minimumWidth: 960
    minimumHeight: 600
    visible: true
    title: engineBridge.applicationName
    color: "#090d14"

    property bool darkTheme: true

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 68
            color: darkTheme ? "#101620" : "#f8fafc"

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 18
                anchors.rightMargin: 18
                spacing: 14

                Image {
                    Layout.preferredWidth: 38
                    Layout.preferredHeight: 38
                    source: "qrc:/torongo/assets/torongo-mark.svg"
                    fillMode: Image.PreserveAspectFit
                }

                Label {
                    text: "TORONGO"
                    color: darkTheme ? "#ffffff" : "#111722"
                    font.pixelSize: 19
                    font.weight: Font.DemiBold
                    letterSpacing: 1.2
                }

                ScrollView {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 40
                    clip: true
                    ScrollBar.horizontal.policy: ScrollBar.AsNeeded
                    ScrollBar.vertical.policy: ScrollBar.AlwaysOff

                    RowLayout {
                        height: 40
                        spacing: 6

                        Repeater {
                            model: engineBridge.tabTitles

                            delegate: Button {
                                text: modelData
                                implicitHeight: 34
                                implicitWidth: Math.min(180, Math.max(112, textMetrics.width + 44))
                                highlighted: engineBridge.activeTabIndex === index
                                onClicked: engineBridge.activateTab(index)
                                TextMetrics { id: textMetrics; text: modelData }
                                background: Rectangle {
                                    radius: 7
                                    color: engineBridge.activeTabIndex === index
                                           ? (darkTheme ? "#1c2635" : "#e7edf5")
                                           : "transparent"
                                    border.width: engineBridge.activeTabIndex === index ? 1 : 0
                                    border.color: darkTheme ? "#2a384a" : "#d6dee8"
                                }
                                contentItem: Text {
                                    text: modelData
                                    color: engineBridge.activeTabIndex === index
                                           ? (darkTheme ? "#f4f8fc" : "#17202c")
                                           : (darkTheme ? "#9aa6b6" : "#667287")
                                    horizontalAlignment: Text.AlignHCenter
                                    verticalAlignment: Text.AlignVCenter
                                    elide: Text.ElideRight
                                }
                            }
                        }
                    }
                }

                Button { text: "+"; onClicked: engineBridge.addTab() }
                Button { text: "×"; onClicked: engineBridge.closeActiveTab() }

                Label {
                    text: engineBridge.platformName
                    color: darkTheme ? "#9da8ba" : "#5d6675"
                    font.pixelSize: 12
                }

                Button {
                    text: darkTheme ? "Light" : "Dark"
                    onClicked: darkTheme = !darkTheme
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 54
            color: darkTheme ? "#0d131d" : "#fdfefe"
            border.width: 1
            border.color: darkTheme ? "#202937" : "#dfe6ef"

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 14
                anchors.rightMargin: 14
                spacing: 8

                ToolButton { text: "←"; enabled: engineBridge.canGoBack; onClicked: engineBridge.goBack() }
                ToolButton { text: "→"; enabled: engineBridge.canGoForward; onClicked: engineBridge.goForward() }
                ToolButton { text: "↻"; onClicked: webView.reload() }

                TextField {
                    id: addressInput
                    Layout.fillWidth: true
                    text: engineBridge.activeUrl
                    placeholderText: "Search with TORONGO or enter a URL"
                    selectByMouse: true
                    color: darkTheme ? "#ffffff" : "#111722"
                    background: Rectangle {
                        radius: 16
                        color: darkTheme ? "#161d29" : "#edf2f7"
                        border.width: 1
                        border.color: darkTheme ? "#293447" : "#d7dfea"
                    }
                    Keys.onReturnPressed: engineBridge.navigate(text)
                    Keys.onEnterPressed: engineBridge.navigate(text)
                }

                ToolButton {
                    text: "Search"
                    onClicked: engineBridge.navigate(addressInput.text)
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: darkTheme ? "#090d14" : "#eef3f8"

            WebEngineView {
                id: webView
                anchors.fill: parent
                visible: engineBridge.activeWebUrl !== "about:blank"
                url: engineBridge.activeWebUrl
            }

            Rectangle {
                anchors.fill: parent
                visible: engineBridge.activeWebUrl === "about:blank"
                color: darkTheme ? "#090d14" : "#eef3f8"

                ColumnLayout {
                    anchors.centerIn: parent
                    width: Math.min(parent.width - 96, 760)
                    spacing: 18

                    Image {
                        Layout.alignment: Qt.AlignHCenter
                        Layout.preferredWidth: 84
                        Layout.preferredHeight: 84
                        source: "qrc:/torongo/assets/torongo-mark.svg"
                        fillMode: Image.PreserveAspectFit
                    }

                    Label {
                        Layout.alignment: Qt.AlignHCenter
                        text: "TORONGO"
                        color: darkTheme ? "#ffffff" : "#111722"
                        font.pixelSize: 32
                        font.weight: Font.Bold
                        letterSpacing: 3
                    }

                    Label {
                        Layout.alignment: Qt.AlignHCenter
                        text: engineBridge.tagLine
                        color: darkTheme ? "#9da8ba" : "#5d6675"
                        font.pixelSize: 15
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        Repeater {
                            model: ["YouTube", "Google", "Wikipedia", "GitHub"]
                            delegate: Button {
                                text: modelData
                                Layout.fillWidth: true
                                implicitHeight: 64
                                background: Rectangle {
                                    radius: 8
                                    color: darkTheme ? "#111923" : "#f7f9fc"
                                    border.width: 1
                                    border.color: darkTheme ? "#202a38" : "#dde5ef"
                                }
                                onClicked: {
                                    const destinations = {
                                        "YouTube": "https://www.youtube.com",
                                        "Google": "https://www.google.com",
                                        "Wikipedia": "https://www.wikipedia.org",
                                        "GitHub": "https://github.com"
                                    }
                                    engineBridge.navigate(destinations[modelData])
                                }
                            }
                        }
                    }

                    Label {
                        Layout.alignment: Qt.AlignHCenter
                        text: engineBridge.engineName + " • Web rendering enabled"
                        color: darkTheme ? "#66758a" : "#7a8595"
                        font.pixelSize: 12
                    }
                }
            }
        }
    }

    Component.onCompleted: {
        if (Qt.platform.os === "windows")
            window.flags |= Qt.Window
    }
}
