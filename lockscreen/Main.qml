import QtQuick 2.15
import QtQuick.Controls 2.15
import SddmComponents 2.0

Rectangle {
    id: root
    width: 1920
    height: 1080
    color: "#1c1c1e"

    Image {
        id: bgWallpaper
        anchors.fill: parent
        source: "wallpaper.png"
        fillMode: Image.PreserveAspectCrop
    }

    // Top-right status bar (Clock + Keyboard layout)
    Row {
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.margins: 18
        spacing: 14

        Text {
            id: topClock
            color: "white"
            font.pixelSize: 14
            font.bold: true
            style: Text.Outline
            styleColor: "#40000000"
            text: Qt.formatDateTime(new Date(), "ddd MMM d  h:mm AP")
        }
    }

    // Giant macOS Tahoe / Sequoia Lock Screen Clock at Top Center
    Column {
        anchors.top: parent.top
        anchors.topMargin: parent.height * 0.11
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 4

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            color: "white"
            font.pixelSize: 22
            font.weight: Font.DemiBold
            style: Text.Outline
            styleColor: "#40000000"
            text: Qt.formatDateTime(new Date(), "dddd, MMMM d")
        }
        Text {
            id: bigClock
            anchors.horizontalCenter: parent.horizontalCenter
            color: "white"
            font.pixelSize: 84
            font.weight: Font.Bold
            style: Text.Outline
            styleColor: "#40000000"
            text: Qt.formatDateTime(new Date(), "h:mm")
        }
    }

    Timer {
        interval: 5000
        running: true
        repeat: true
        onTriggered: {
            topClock.text = Qt.formatDateTime(new Date(), "ddd MMM d  h:mm AP")
            bigClock.text = Qt.formatDateTime(new Date(), "h:mm")
        }
    }

    // Bottom Center User Avatar + Liquid Glass Password Pill
    Column {
        anchors.bottom: parent.bottom
        anchors.bottomMargin: parent.height * 0.14
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 12

        // Circular User Avatar
        Rectangle {
            width: 86
            height: 86
            radius: 43
            anchors.horizontalCenter: parent.horizontalCenter
            color: "#55ffffff"
            border.color: "#ccffffff"
            border.width: 2

            Text {
                anchors.centerIn: parent
                text: (userModel.lastUser || "U").charAt(0).toUpperCase()
                color: "white"
                font.pixelSize: 36
                font.bold: true
            }
        }

        // Username Label
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: userModel.lastUser || "User"
            color: "white"
            font.pixelSize: 17
            font.bold: true
            style: Text.Outline
            styleColor: "#50000000"
        }

        // Translucent Password Input Pill
        Rectangle {
            width: 230
            height: 36
            radius: 18
            color: "#66ffffff"
            border.color: "#bbffffff"
            border.width: 1.2
            anchors.horizontalCenter: parent.horizontalCenter

            TextInput {
                id: passwordBox
                anchors.fill: parent
                anchors.leftMargin: 14
                anchors.rightMargin: 14
                verticalAlignment: TextInput.AlignVCenter
                echoMode: TextInput.Password
                color: "#111113"
                font.pixelSize: 14
                focus: true

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    text: "Enter Password"
                    color: "#44111113"
                    visible: passwordBox.text.length === 0
                    font.pixelSize: 13
                }

                Keys.onReturnPressed: sddm.login(userModel.lastUser, passwordBox.text, sessionModel.lastIndex)
                Keys.onEnterPressed: sddm.login(userModel.lastUser, passwordBox.text, sessionModel.lastIndex)
            }
        }

        Text {
            id: errorMsg
            anchors.horizontalCenter: parent.horizontalCenter
            color: "#ff6b6b"
            font.pixelSize: 12
            text: ""
        }
    }

    // Bottom Power Controls (Sleep, Restart, Shut Down)
    Row {
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 24
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 28

        Button {
            text: "Restart"
            flat: true
            contentItem: Text { text: "Restart"; color: "white"; font.pixelSize: 13; font.bold: true }
            onClicked: sddm.reboot()
        }
        Button {
            text: "Shut Down"
            flat: true
            contentItem: Text { text: "Shut Down"; color: "white"; font.pixelSize: 13; font.bold: true }
            onClicked: sddm.powerOff()
        }
    }

    Connections {
        target: sddm
        function onLoginFailed() {
            errorMsg.text = "Incorrect password — try again"
            passwordBox.text = ""
        }
    }
}
