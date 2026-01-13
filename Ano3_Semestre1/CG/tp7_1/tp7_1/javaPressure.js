const pressureCss = document.getElementById("pressureCss");
const carView = document.getElementById("carView");

export function pressureWhiteCss() {
    pressureCss.href = "stylePressureWhite.css"
    carView.src = "tirepressureWhite.jpg"
}

export function pressureBlackCss() {
    pressureCss.href = "stylePressureBlack.css"
    carView.src = "tirepressureBlack.jpg"
}