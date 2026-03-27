let minval;
let maxval;
let randomNum;
const submitBtn = document.getElementById("submitBtn");
const minValInput = document.getElementById("minValInput");
const maxValInput = document.getElementById("maxValInput");
const resetBtn = document.getElementById("resetBtn");
const genBtn = document.getElementById("genBtn");

submitBtn.onclick = function(){
    minval = Number(minValInput.value);
    maxval = Number(maxValInput.value);
}

resetBtn.onclick = function(){
    minValInput.value = `0`;
    maxValInput.value = `0`;
    document.getElementById("centralLabel").textContent = `0`;
}

genBtn.onclick = function(){
    randomNum = Math.floor((Math.random() * (Math.abs(maxval - minval + 1)))) + minval;
    document.getElementById("centralLabel").textContent = String(randomNum);
}