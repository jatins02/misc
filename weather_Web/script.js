const tempLabel = document.getElementById("tempLabel");
const emojiLabel = document.getElementById("emojiLabel");
const weatherDescLabel = document.getElementById("weatherDescLabel");
const searchBox = document.getElementById("searchBox");
const searchIcon = document.getElementById("searchIcon");
const windLabel = document.getElementById("windLabel");
const unit_systems = document.querySelectorAll(".unit");
const metricBtn = document.getElementById("metric");
const imperialBtn = document.getElementById("imperial");
const standardBtn = document.getElementById("standard");
const api_key = 'ebb1b4f392ed92236c6c7d0926262fa0';

let placename;
let system = "metric";       //units can be metric for celsius, imperial for fahrenheit or standard for kelvin.

unit_systems.forEach((btn, index, array) => {
    btn.addEventListener("click", () => {
        for (button of array){
            button.classList.remove("selected");
        }
        system = btn.textContent;
        btn.classList.add("selected");
    })
})

function searchbtnclicked(){
    placename = searchBox.value;
    getWeatherData(placename);
}

document.addEventListener("keydown", function(event){
    if ((event.key) === "Enter"){
        searchbtnclicked();
    }
});


function getWeatherData(placename){
    let url = `http://api.openweathermap.org/data/2.5/weather?q=${placename}&appid=${api_key}&units=${system}`; 
    fetch(url)
        .then(response => {
            if (!response.ok){
                weatherDescLabel.textContent = "couldn't fetch data...";
                tempLabel.textContent = "";
                emojiLabel.textContent = "";
                windLabel.textContent = "";
                weatherDescLabel.style.backgroundColor = "hsl(0, 1%, 46%)";
                tempLabel.style.backgroundColor = "hsl(270, 1%, 59%)";
                windLabel.style.backgroundColor = "hsl(270, 1%, 59%)";
                windLabel.style.boxShadow = "none";
                throw new Error("couldn't fetch data...");
                
            }
            return response.json();
        })
        .then(data => consolidateWeatherData(data))
        .then(array => {
            weatherDescLabel.style.backgroundColor = "hsl(0, 1%, 46%)";
            tempLabel.style.backgroundColor = "hsl(195, 31%, 45%)";
            windLabel.style.backgroundColor = "lavenderblush";
            windLabel.style.boxShadow = "0px 0px 5px hsl(0, 50%, 88%)";
            showWeatherConditions(array);
        })
        .catch(err => console.error(err));
}

function consolidateWeatherData(data){
    console.log(data);
    let temp = data.main["temp"];
    let weatherid = data.weather[0]['id'];
    let weatherDesc = data.weather[0]["description"];
    let windDesc = [data.wind["speed"], data.wind["deg"]];
    let weatherConditions = [temp, weatherid, weatherDesc, windDesc];
    return weatherConditions;
}

function showWeatherConditions(array){
    let temp = array[0];
    let weatherid = array[1];
    let weatherDesc = array[2];
    let windDesc = array[3];
    let unit;
    let windspeedunit;

    if (system == "metric"){
        unit = "°C";
        windspeedunit = "km/h";
        windDesc[0] = (windDesc[0] * 3.6).toFixed(2);
    }
    else if (system == "imperial"){
        unit = "°F";
        windspeedunit = "mi/h";
    }
    else if (system == "standard"){
        unit = "K";
        windspeedunit = "m/s";
    }
    else{
        unit = system;
    }

    tempLabel.textContent = `${temp} ${unit}`;
    weatherDescLabel.textContent = weatherDesc;
    windLabel.textContent = `wind-speed:    ${windDesc[0]} ${windspeedunit}
wind-direction: ${windDesc[1]} deg`;
    emojiLabel.textContent = showEmoji(weatherid);
}

function showEmoji(weatherid){
    switch (true){
        case (weatherid >= 200 && weatherid <= 220):
            return "🌦️";
            break;
        case 232:
            return "⛈️";
            break;
        case (weatherid >= 300 && weatherid <= 399):
            return "☂️";
            break;
        case (weatherid === 500 || weatherid === 521):
            return "☔";
            break;
        case (weatherid === 502):
            return "🌧️";
            break;
        case (weatherid === 511):
            return "🌨️";
            break;
        case (weatherid >= 600 && weatherid <= 699):
            return "❄️";
            break;
        case (weatherid >= 700 && weatherid <= 711):
            return "🌫️";
            break;
        case (weatherid === 721):
            return "🌁";
            break;
        case weatherid === 781:
            return "🌪️";
            break;
        case weatherid === 800:
            return "☀️";
            break;
        case weatherid === 801:
            return "🌤️";
            break;
        case weatherid === 802:
            return "⛅";
            break;
        case (weatherid > 802 && weatherid <= 899):
            return "🌥️";
            break;
    }

}


