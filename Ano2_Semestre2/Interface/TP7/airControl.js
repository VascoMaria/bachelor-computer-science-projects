let counterDisplayElem = document.querySelector('.counter-display');
let counterMinusElem = document.querySelector('.counter-minus');
let counterPlusElem = document.querySelector('.counter-plus');

let count = counterDisplayElem.innerHTML;

updateDisplay();



counterPlusElem.addEventListener("click",()=>{
    count++;
    updateDisplay();
    changeImg();
}) ;

counterMinusElem.addEventListener("click",()=>{
    count--;
    updateDisplay();
    changeImg();
});

function updateDisplay(){
    counterDisplayElem.innerHTML = count;

};

function changeImg(){
    if (count >= 25){
        document.getElementById('tera').src='temperaturaQuente.png';
    } else{
        document.getElementById('tera').src='temperatura.png';
    }
}

