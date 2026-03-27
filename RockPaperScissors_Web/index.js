const rockBtn = document.getElementById("rockBtn");
const paperBtn = document.getElementById("paperBtn");
const scissorsBtn = document.getElementById("scissorsBtn");
const playerchoicelabel = document.getElementById("playerChoice");
const computerchoicelabel = document.getElementById("computerChoice");
const resultlabel = document.getElementById("result");

const buttons = document.querySelectorAll(".buttons");

buttons.forEach(btn => {
    btn.addEventListener("click", event => {
        gameBegins(event.target.id);
    });
});

function gameBegins(playerChoiceBtn){
    let randomIndex = Math.floor(Math.random() * 3);
    let computerchoice = ["rock", "paper", "scissors"][randomIndex];

    playerchoice = playerChoiceBtn.slice(0, -3);

    updateChoiceLabels(playerchoice, computerchoice);
    gameMechanics(playerchoice, computerchoice);
};

function updateChoiceLabels(playerchoice, computerchoice){
    playerchoicelabel.textContent = `player: ${playerchoice}`;
    computerchoicelabel.textContent = `computer: ${computerchoice}`
}

function gameMechanics(playerchoice, computerchoice){
    if (playerchoice === computerchoice){
        resultlabel.textContent = `DRAW!`;
    }

    else if ((playerchoice === "paper" && computerchoice === "rock") || 
             (playerchoice === "rock" && computerchoice === "scissors") ||
             (playerchoice === "scissors" && computerchoice === "paper")){
                resultlabel.textContent = `PLAYER WINS!!`
            }
            
    else{
        resultlabel.textContent = `COMPUTER WINS`;
    }
}