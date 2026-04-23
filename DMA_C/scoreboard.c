#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int getIntegerOnly(char *mssg);
void addplayers(int ***teams, int team_number, int players, int *player_counter);

int main(){

    int n = 0;
    printf("How many teams participating? ");
    scanf(" %d", &n);

    int *player_counter = (int *)calloc(n, sizeof(int));       // will store the number of players in each team.
    if (player_counter == NULL){
        fprintf(stderr, "Memory allocation for the players array failed...\n");
        exit(1);
    }

    int **teams = (int **)malloc(sizeof(int *) * n);            // pointer to the 2d array storing scores of players in each team.
    if (teams == NULL){
        fprintf(stderr, "Memory allocation for the teams array failed...\n");
        exit(1);
    }

    for (int i = 0; i < n; i++){
        char *buffer = (char *)malloc(sizeof(char)*69);
        snprintf(buffer, 32, "Enter no. of players in team %d.\n", i+1);
        int num = getIntegerOnly(buffer);

        *(player_counter+i) = num;

        // allocate these many scores into the array.
        int *arr = (int *)calloc(num, sizeof(int));
        if (arr == NULL){
            fprintf(stderr, "Memory allocation for team %d failed...\n", i+1);
            exit(1);
        }

        *(teams + i) = arr;
    }


    // if any teams want to add players
    int changing = 1;
    printf("Any team adding furthur players...\n");
    while (changing){
        char *tempStr_buffer1 = "Team No. : ";
        int team_number = getIntegerOnly(tempStr_buffer1);
        if (team_number > 0 && team_number <= n){
            char *tempStr_buffer2 = "No. of players to be added: ";
            int players = getIntegerOnly(tempStr_buffer2);

            addplayers(&teams, team_number, players, player_counter);
            player_counter[team_number - 1] += players;
        }

        else if(team_number == 0){
            changing = 0;
        }

        else {
            printf("Invalid Team number, Try Again.\n");
            continue;
        }
    }

    // fill values into the spaces


    // --------------------------
    // printing the scores, get the winner and print it
    for (int i = 0; i < n; i++){
        for (int j = 0; j < *(player_counter+i); j++){
            printf("%d ", *(*(teams+i)+j));
        }
        printf("\n");
    }


    // ------------------------------
    // freeing up memory

    for (int i = 0; i < n; i++){
        free(*(teams+i));
    }
    free(teams);
    free(player_counter);

    return 0;
}

void addplayers(int ***teams, int team_number, int players, int *player_counter){
    int **mtx = *teams;

    int curr_total = *(player_counter+team_number-1)+players;
    int *arr = (int *)realloc(*(mtx+team_number-1), curr_total*sizeof(int));
    if (arr == NULL){
        fprintf(stderr, "Memory reallocation failed, can't add new players...\n");
        exit(1);
    }

    for (int i = curr_total-players; i<curr_total; i++){
        *(arr+i) = 0;
    }

    *(mtx+team_number-1) = arr;
}

int getIntegerOnly(char *mssg){
    int num;
    printf("\n%s", mssg);

    if (scanf("%d", &num) != 1){
        printf("No valid digits were entered...\n");
        while(getchar() != '\n');
        return 0;
    }
    return num;
}










