import {pressureWhiteCss} from '/javaPressure.js';
import {pressureBlackCss} from '/javaPressure.js';

let quickButtonBlack = document.getElementById("quickButtonBlack");
let quickButtonWhite = document.getElementById("quickButtonWhite");
let whiteButton = document.getElementById("whiteButton");
let blackButton = document.getElementById("blackButton");
let okButton = document.getElementById("okButton");
let alert = document.getElementById("alert");
let style = document.getElementById("style");

function Horas(){
    var data = new Date();
    var horas = data.getHours();
    var minutos = data.getMinutes();
    var segundos = data.getSeconds();

    horas = horas < 10 ? "0" + horas : horas;
    minutos = minutos < 10 ? "0" + minutos : minutos;
    segundos = segundos < 10 ? "0" + segundos : segundos;

    var tempoDisplay = horas + ":" + minutos + ":" + segundos;
    var tempo =window.document.getElementById('Tempo');
    tempo.innerHTML = tempoDisplay;
    
    
    if (segundos == 50){                                                                                                                                                                                                                            
        alert.hidden = false;                                                                        
        okButton.hidden = false;
    }
}                                               



                                                  
quickButtonBlack.addEventListener("click", ()=>{
    loadQuickControl();
    pressureBlackCss();
})   

quickButtonWhite.addEventListener("click", ()=>{
    loadQuickControl();
    pressureWhiteCss();
})

function loadQuickControl(){
    location.href = "quickcontrol.html";
} 


whiteButton.addEventListener("click", ()=>{
    style.href = "menuWhite.css";
    whiteButton.hidden = true;
    blackButton.hidden = false;

    quickButtonBlack.hidden = true;
    quickButtonWhite.hidden = false;
})

blackButton.addEventListener("click", ()=>{
    style.href = "styleMenu.css";
    whiteButton.hidden = false;
    blackButton.hidden = true;
    
    quickButtonBlack.hidden = false;
    quickButtonWhite.hidden = true;
})

okButton.addEventListener("click", () =>{
     alert.hidden = true;
     okButton.hidden = true;
}
)



setInterval(Horas,500);