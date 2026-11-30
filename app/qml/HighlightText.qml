import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Read-only text that can be highlighted by touch.
//
//  * Reading mode: long-press a word, keep your finger down and drag to extend the selection,
//    then pick a colour (or Copy) from the bar that appears. Tap an existing highlight to
//    recolour, copy or remove it. Scrolling works as normal.
//  * Pen mode (penMode: true): drag straight across the text to paint with penColor,
//    or erase when penColor is -1. Selections snap to whole words.
//
// Offsets are UTF-16 positions in `text`, where "\n" counts as one character.
Item {
    id: root

    property string text: ""
    property var spans: []          // [{ start, end, color }]
    property bool penMode: false
    property int penColor: 0        // index into Theme.highlightColors, -1 erases
    property alias font: edit.font
    property color textColor: Theme.text

    signal paint(int start, int end, int color)
    signal copyRequested(string text)

    // Current selection (word-snapped), -1 when nothing is selected.
    property int selStart: -1
    property int selEnd: -1
    property int anchorStart: -1
    property int anchorEnd: -1
    property int tappedSpan: -1
    readonly property bool hasSelection: selStart >= 0 && selEnd > selStart

    implicitHeight: edit.implicitHeight
    implicitWidth: 200

    function clearSelection() {
        selStart = selEnd = anchorStart = anchorEnd = -1
        tappedSpan = -1
    }

    function escapeHtml(s) {
        return s.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;").replace(/\n/g, "<br>")
    }

    // One <span> per run of characters with the same look. Spans add no characters, and <br>
    // is exactly one position, so document positions equal offsets into `text`.
    function buildHtml(t, list, s0, s1) {
        const n = t.length
        if (n === 0)
            return ""
        const colour = new Array(n).fill(-1)
        for (const s of list || []) {
            for (let i = Math.max(0, s.start); i < Math.min(n, s.end); ++i)
                colour[i] = s.color
        }
        const selected = i => s0 >= 0 && i >= s0 && i < s1
        let html = ""
        let i = 0
        while (i < n) {
            let j = i + 1
            while (j < n && colour[j] === colour[i] && selected(j) === selected(i))
                ++j
            const chunk = escapeHtml(t.substring(i, j))
            if (selected(i))
                html += '<span style="background-color:' + Theme.selection + ';color:#FFFFFF">' + chunk + "</span>"
            else if (colour[i] >= 0)
                html += '<span style="background-color:' + Theme.highlightColors[colour[i] % Theme.highlightColors.length]
                        + ';color:' + Theme.highlightInk + '">' + chunk + "</span>"
            else
                html += chunk
            i = j
        }
        return html
    }

    function isSpace(c) {
        return c === " " || c === "\n" || c === "\t"
    }

    // Index of the character under (x, y), or -1.
    function charAt(x, y) {
        const n = root.text.length
        if (n === 0)
            return -1
        let p = Math.max(0, Math.min(n - 1, edit.positionAt(x, y)))
        const r = edit.positionToRectangle(p)
        // positionAt returns the nearest caret position; step back when the point is on the
        // previous character of the same line.
        if (p > 0 && x < r.x && Math.abs(y - (r.y + r.height / 2)) < r.height)
            p -= 1
        return p
    }

    function wordAround(i) {
        const t = root.text
        if (i < 0)
            return null
        if (isSpace(t[i])) {
            // Snap to the nearest word, preferring the one after.
            let k = i
            while (k < t.length && isSpace(t[k]))
                ++k
            if (k >= t.length) {
                k = i
                while (k > 0 && isSpace(t[k]))
                    --k
                if (isSpace(t[k]))
                    return null
            }
            i = k
        }
        let s = i, e = i + 1
        while (s > 0 && !isSpace(t[s - 1]))
            --s
        while (e < t.length && !isSpace(t[e]))
            ++e
        return [s, e]
    }

    function spanAt(i) {
        for (let k = 0; k < (spans || []).length; ++k)
            if (i >= spans[k].start && i < spans[k].end)
                return k
        return -1
    }

    function beginAt(x, y) {
        const w = wordAround(charAt(x, y))
        tappedSpan = -1
        bar.close()
        if (!w) {
            clearSelection()
            return false
        }
        anchorStart = selStart = w[0]
        anchorEnd = selEnd = w[1]
        return true
    }

    function extendTo(x, y) {
        if (anchorStart < 0)
            return
        const w = wordAround(charAt(x, y))
        if (!w)
            return
        selStart = Math.min(anchorStart, w[0])
        selEnd = Math.max(anchorEnd, w[1])
    }

    function showBar() {
        const r = edit.positionToRectangle(selEnd)
        const top = edit.positionToRectangle(selStart)
        bar.x = Math.max(0, Math.min(root.width - bar.width, r.x - bar.width / 2))
        // Above the selection like the system text toolbar, unless that would hit the top of the window.
        const above = top.y - bar.height - 8
        bar.y = root.mapToItem(null, 0, above).y > 64 ? above : r.y + r.height + 8
        bar.open()
    }

    function applyColor(c) {
        if (hasSelection)
            root.paint(selStart, selEnd, c)
        bar.close()
    }

    TextEdit {
        id: edit
        width: root.width
        readOnly: true
        selectByMouse: false
        activeFocusOnPress: false
        textFormat: TextEdit.RichText
        wrapMode: TextEdit.Wrap
        color: root.textColor
        text: root.buildHtml(root.text, root.spans, root.selStart, root.selEnd)
    }

    MouseArea {
        id: area
        anchors.fill: edit
        pressAndHoldInterval: 400
        // Inside a Flickable: let it scroll unless the user is highlighting.
        property bool holding: false
        preventStealing: root.penMode || holding

        onPressed: (mouse) => {
            holding = false
            if (root.penMode)
                root.beginAt(mouse.x, mouse.y)
        }
        onPressAndHold: (mouse) => {
            if (root.penMode)
                return
            holding = true
            root.beginAt(mouse.x, mouse.y)
        }
        onPositionChanged: (mouse) => {
            if (root.penMode || holding)
                root.extendTo(mouse.x, mouse.y)
        }
        onReleased: {
            if (root.penMode) {
                if (root.hasSelection)
                    root.paint(root.selStart, root.selEnd, root.penColor)
                root.clearSelection()
            } else if (holding && root.hasSelection) {
                root.showBar()
            }
            holding = false
        }
        onCanceled: {
            holding = false
            if (!bar.visible)
                root.clearSelection()
        }
        onClicked: (mouse) => {
            if (root.penMode)
                return
            const k = root.spanAt(root.charAt(mouse.x, mouse.y))
            if (k < 0) {
                bar.close()
                return
            }
            root.tappedSpan = k
            root.selStart = root.spans[k].start
            root.selEnd = root.spans[k].end
            root.showBar()
        }
    }

    Popup {
        id: bar
        padding: 6
        margins: 8
        modal: false
        focus: false
        closePolicy: Popup.CloseOnPressOutside | Popup.CloseOnEscape
        onClosed: root.clearSelection()

        background: Rectangle {
            radius: 22
            color: Theme.surfaceHigh
            border.color: Theme.border
        }

        contentItem: RowLayout {
            spacing: 4
            Repeater {
                model: Theme.highlightColors.length
                delegate: AbstractButton {
                    implicitWidth: 40
                    implicitHeight: 40
                    onClicked: root.applyColor(index)
                    Accessible.name: Theme.highlightNames[index] + " highlight"
                    contentItem: Item {
                        Rectangle {
                            anchors.centerIn: parent
                            width: 26
                            height: 26
                            radius: 13
                            color: Theme.highlightColors[index]
                            border.width: root.tappedSpan >= 0 && root.spans[root.tappedSpan]
                                          && root.spans[root.tappedSpan].color === index ? 3 : 0
                            border.color: Theme.text
                        }
                    }
                }
            }
            ToolButton {
                text: "Copy"
                font.pixelSize: 13
                onClicked: {
                    root.copyRequested(root.text.substring(root.selStart, root.selEnd))
                    bar.close()
                }
            }
            ToolButton {
                visible: root.tappedSpan >= 0
                text: "Remove"
                font.pixelSize: 13
                onClicked: root.applyColor(-1)
            }
        }
    }
}
