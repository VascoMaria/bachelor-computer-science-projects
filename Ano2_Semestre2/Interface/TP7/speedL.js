let counterDisplayHWElem = document.querySelector('.counter-display-HW');
let counterMinusHWElem = document.querySelector('.counter-minus-HW');
let counterPlusHWElem = document.querySelector('.counter-plus-HW');

let counterDisplayNonCRElem = document.querySelector('.counter-display-NonCR');
let counterMinusNonCRElem = document.querySelector('.counter-minus-NonCR');
let counterPlusNonCRElem = document.querySelector('.counter-plus-NonCR');

let counterDisplayCRElem = document.querySelector('.counter-display-CR');
let counterMinusCRElem = document.querySelector('.counter-minus-CR');
let counterPlusCRElem = document.querySelector('.counter-plus-CR');

let countHW = counterDisplayHWElem.innerHTML;
let countNonCR = counterDisplayNonCRElem.innerHTML;
let countCR = counterDisplayCRElem.innerHTML;

counterPlusHWElem.addEventListener("click",()=>{
    countHW++;
    updateDisplayHW();
}) ;

counterMinusHWElem.addEventListener("click",()=>{
    countHW--;
    updateDisplayHW();
});

function updateDisplayHW(){
    counterDisplayHWElem.innerHTML = countHW;

};

counterPlusNonCRElem.addEventListener("click",()=>{
    countNonCR++;
    updateDisplayNonCR();
}) ;

counterMinusNonCRElem.addEventListener("click",()=>{
    countNonCR--;
    updateDisplayNonCR();
});

function updateDisplayNonCR(){
    counterDisplayNonCRElem.innerHTML = countNonCR;

};

counterPlusCRElem.addEventListener("click",()=>{
    countCR++;
    updateDisplayCR();
}) ;

counterMinusCRElem.addEventListener("click",()=>{
    countCR--;
    updateDisplayCR();
});

function updateDisplayCR(){
    counterDisplayCRElem.innerHTML = countCR;

};