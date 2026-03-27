const searchBar = document.getElementById("searchBar");
const searchBtn = document.getElementById("searchBtn");
const infoLabel = document.getElementById("infoLabel");
let pokelink;

function searchPokemon(){
    pokeName = searchBar.value.toLowerCase();
    pokelink = `https://pokeapi.co/api/v2/pokemon/${pokeName}`;
    
    fetch(pokelink)
        .then(response => {
            if(!response.ok){
                infoLabel.textContent = "could not retrieve the pokemon";
                throw new Error ("could not retrieve the pokemon");
            }
            return response.json();
        })
        .then(data => displayData(data))
        .catch(err => console.error(err));
}

function displayData(data){
    let height = data.height;
    let weight = data.weight;
    let id = data.id;
    let base_xp = data.base_experience;
    let infoString = ` 
    height: ${height}\n
    weight: ${weight}\n
    id: ${id}\n
    base xp: ${base_xp}`;
    infoLabel.textContent = infoString;

}

//height, weight, id, base experience