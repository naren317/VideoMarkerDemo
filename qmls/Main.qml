import QtQuick
import ImageHandler 1.0
import QtMultimedia
import QtQuick.Window
import QtQuick.Controls

Window {
    title: qsTr("Video - Strategy Design Pattern Demo")
    width: Screen.width
    height: Screen.height
    visible: true

    property real buttonSpacing: width * 0.06
    property bool gstreamerButton: false

    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "orange" }
            GradientStop { position: 0.33; color: "white" }
            GradientStop { position: 1.0; color: "green" }
        }
    }

    Row {
        anchors.fill: parent

        Rectangle {
            height: parent.height
            width: parent.width * 0.2
            color: "transparent"

            Text {
                id: markerWidthText
                text: "Marker Width"
                color: "black"
                font.pointSize: 20
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.topMargin: parent.height * 0.04
                anchors.top: parent.top
            }

            Button {
                id: markerWidthIncrease
                text: "+"
                anchors.top: markerWidthText.bottom
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.horizontalCenterOffset: -parent.width * 0.15
                anchors.topMargin: height * 0.5
                height: parent.height * 0.04
                width: parent.width * 0.2
                background: Rectangle {
                    border.color: "blue"
                    border.width: 2
                    radius: 10
                }
            }

            Button {
                id: markerWidthDecrease
                text: "-"
                anchors.top: markerWidthIncrease.top
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.horizontalCenterOffset: parent.width * 0.15
                height: parent.height * 0.04
                width: parent.width * 0.2
                background: Rectangle {
                    border.color: "blue"
                    border.width: 2
                    radius: 10
                }
            }

            Button {
                id: gstreamer
                text: "Gstreamer Video Renderer"
                anchors.verticalCenter: parent.verticalCenter
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.verticalCenterOffset: -buttonSpacing
                height: parent.height * 0.1
                width: parent.width * 0.8
                font.pointSize: 15

                onClicked: gstreamerButton = true

                background: Rectangle {
                    border.color: "black"
                    border.width: gstreamerButton ? 4 : 0
                    radius: 10
                    gradient: Gradient {
                        GradientStop { position: 0.0; color: "red" }
                        GradientStop { position: 0.33; color: "orange" }
                        GradientStop { position: 1.0; color: "yellow" }
                    }
                }
            }


            Button {
                id: qtNative
                text: "Qt Inbuilt Video Renderer"
                anchors.verticalCenter: parent.verticalCenter
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.verticalCenterOffset: buttonSpacing
                height: parent.height * 0.1
                width: parent.width * 0.8
                onClicked: gstreamerButton = false
                font.pointSize: 15
                background: Rectangle {
                    border.color: "black"
                    border.width: !gstreamerButton ? 4 : 0
                    radius: 10
                    gradient: Gradient {
                        GradientStop { position: 0.0; color: "red" }
                        GradientStop { position: 0.33; color: "orange" }
                        GradientStop { position: 1.0; color: "yellow" }
                    }
                }
            }
        }

        VideoOutput {

            id: vidOutput
            height: parent.height
            anchors.right: parent.right
            anchors.top: parent.top

            width: parent.width * 0.8
            Canvas {
                id: overlayCanvas
                anchors.fill: parent
                property real mouse_X: 0
                property real mouse_Y: 0

                function clearCanvas() {
                    var ctx = getContext("2d")
                    ctx.reset()
                    requestPaint()
                }

                onPaint: {
                    var ctx = getContext("2d")
                    ctx.lineWidth = 7
                    ctx.strokeStyle = "red"
                    ctx.moveTo(mouse_X, mouse_Y)
                    ctx.lineTo(mouseClick.mouseX, mouseClick.mouseY)
                    ctx.stroke()
                    mouse_X = mouseClick.mouseX
                    mouse_Y = mouseClick.mouseY
                }

                MouseArea {
                    id: mouseClick
                    anchors.fill: parent
                    onPressed: () => {
                                   overlayCanvas.mouse_X = mouseClick.mouseX
                                   overlayCanvas.mouse_Y = mouseClick.mouseY
                               }

                    onPositionChanged: ()=> overlayCanvas.requestPaint()
                    acceptedButtons: Qt.LeftButton | Qt.RightButton

                    onClicked: (event) => {

                                   if (event.button === Qt.RightButton)
                                   {
                                       overlayCanvas.clearCanvas()
                                   }
                               }
                }
            }
        }

    }
    ImageHandler {
        videoSink: vidOutput
    }
}
