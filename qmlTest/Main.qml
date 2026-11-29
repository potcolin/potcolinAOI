import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic

ApplicationWindow {
    id: window
    width: 640
    height: 480
    minimumWidth: 320
    minimumHeight: 400
    visible: true
    title: qsTr("qmlTest application.")

    property bool lightMode: Application.styleHints.colorScheme === Qt.Light
    property color reallyDark: "#1f1f1f"
    property color dark: "#262626"
    property color reallyLight: "#e7e7e7"
    property color light: "#e0e0e0"
    property color foreground: lightMode ? window.dark : window.light
    property color secondaryText: lightMode ? "#6b6b6b" : "#a8a8a8"

    Component.onCompleted: viewModel.refresh()

    GridLayout {
        id: grid
        columns: width > 400 ? 1 : 2
        rowSpacing: 0
        columnSpacing: 0
        anchors.fill: parent

        Rectangle {
            id: rectangle1
            color: window.lightMode ? window.reallyLight : window.reallyDark
            Layout.fillHeight: true
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 24
                spacing: 6

                RowLayout {
                    Layout.fillWidth: true

                    Label {
                        text: viewModel.city
                        color: window.foreground
                        font.pixelSize: 26
                        font.bold: true
                        Layout.fillWidth: true
                    }

                    BusyIndicator {
                        running: viewModel.loading
                        visible: running
                        implicitWidth: 28
                        implicitHeight: 28
                    }
                }

                RowLayout {
                    spacing: 16

                    Label {
                        text: viewModel.hasReport ? viewModel.temperature + "℃" : "--"
                        color: window.foreground
                        font.pixelSize: 64
                        fontSizeMode: Text.Fit
                        minimumPixelSize: 28
                        Layout.alignment: Qt.AlignVCenter
                    }

                    Label {
                        text: viewModel.hasReport ? viewModel.weather : qsTr("暂无数据")
                        color: window.foreground
                        font.pixelSize: 24
                        Layout.alignment: Qt.AlignVCenter
                    }
                }

                Label {
                    text: viewModel.hasReport ? viewModel.temperatureRange : ""
                    color: window.secondaryText
                    font.pixelSize: 16
                }

                Label {
                    text: viewModel.hasReport
                          ? qsTr("湿度 %1    空气质量 %2").arg(viewModel.humidity).arg(viewModel.airQuality)
                          : ""
                    color: window.secondaryText
                    font.pixelSize: 16
                }

                Label {
                    text: viewModel.hasReport ? viewModel.wind : ""
                    color: window.secondaryText
                    font.pixelSize: 16
                }

                Label {
                    text: viewModel.tip
                    visible: text.length > 0
                    color: window.secondaryText
                    font.pixelSize: 14
                    wrapMode: Text.Wrap
                    Layout.fillWidth: true
                    Layout.topMargin: 8
                }

                Item { Layout.fillHeight: true }

                Label {
                    text: viewModel.errorMessage
                    visible: text.length > 0
                    color: "#d05050"
                    font.pixelSize: 14
                    wrapMode: Text.Wrap
                    Layout.fillWidth: true
                }

                Label {
                    text: viewModel.hasReport ? qsTr("更新于 %1").arg(viewModel.updateTime) : ""
                    color: window.secondaryText
                    font.pixelSize: 12
                }
            }
        }

        Rectangle {
            id: rectangle2
            color: window.lightMode ? window.light : window.dark
            Layout.fillHeight: true
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 24
                spacing: 12

                ComboBox {
                    id: cityBox
                    Layout.fillWidth: true
                    model: viewModel.cities
                    currentIndex: Math.max(0, viewModel.cities.indexOf(viewModel.city))
                    onActivated: viewModel.selectCity(currentText)
                }

                Button {
                    text: qsTr("刷新天气")
                    Layout.fillWidth: true
                    enabled: !viewModel.loading
                    onClicked: viewModel.refresh()
                }

                Item { Layout.fillHeight: true }

                Button {
                    id: button1
                    text: window.lightMode ? qsTr("\u263D  Dark mode")
                                           : qsTr("\u263C  Light mode")
                    Layout.alignment: Qt.AlignHCenter

                    contentItem: Text {
                        text: button1.text
                        color: window.lightMode ? window.light : window.dark
                        font: button1.font
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    background: Rectangle {
                        implicitWidth: 120
                        implicitHeight: 36
                        radius: 8
                        color: window.lightMode ? window.dark : window.light
                    }

                    onClicked: window.lightMode = !window.lightMode
                }
            }
        }
    }
}
