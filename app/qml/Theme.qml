pragma Singleton
import QtQuick

QtObject {
    readonly property color background: "#0D121B"
    readonly property color surface: "#151C28"
    readonly property color surfaceHigh: "#1E2736"
    readonly property color border: "#263044"
    readonly property color text: "#E8EDF5"
    readonly property color textMuted: "#8A97AC"
    readonly property color accent: "#3DDC97"
    readonly property color accentText: "#04130C"
    readonly property color blue: "#5AA9FF"
    readonly property color purple: "#B388FF"
    readonly property color orange: "#FFB454"
    readonly property color pink: "#FF7AB6"
    readonly property color danger: "#FF6B6B"
    readonly property color warning: "#FFC861"

    readonly property int radius: 14
    readonly property int gutter: 16

    function tint(c, alpha) {
        return Qt.rgba(c.r, c.g, c.b, alpha)
    }

    function money(value) {
        const sign = value < 0 ? "−" : ""
        return sign + "$" + Math.abs(value).toFixed(2)
    }

    function signed(value, digits) {
        const d = digits === undefined ? 1 : digits
        if (Math.abs(value) < Math.pow(10, -d) / 2)
            return (0).toFixed(d)
        return (value > 0 ? "+" : "−") + Math.abs(value).toFixed(d)
    }

    function clock(seconds) {
        const s = Math.max(0, Math.ceil(seconds))
        const m = Math.floor(s / 60)
        const r = s % 60
        return m + ":" + (r < 10 ? "0" : "") + r
    }
}
