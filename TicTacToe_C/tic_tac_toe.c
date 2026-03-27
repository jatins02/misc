#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void handle_player_move(char *gameArr, int *playermoves, int playerturns);
void handle_computer_move(char *gameArr, int *computermoves, int computerturns);
void draw_grid(char *gameArr);
void clearScreen();
int check_game_ended(int *movesarr, char *curr_player_label, int computerturns, int playerturns, int winning_conditions[][3]);
int is_present(int *arr, int num, int arrlength);


int main(){

    // for now computer is always playing "x" and player is always playing "o"

    int winning_conditions[8][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9},
                                  {1, 4, 7}, {2, 5, 8}, {3, 6, 9}, 
                                  {1, 5, 9}, {3, 5, 7}};
    char gameArr[9] = {' ',' ',' ',' ',' ',' ',' ',' ',' '};
    int computermoves[6] = {0};         // stores the grid box numbers of the moves made by the computer
    int playermoves[6] = {0};           // stores the grid box numbers of the moves made by the player
    int computerturns = 0;
    int playerturns = 0;

    printf("=================== GAME BEGINS =========================\n\n");

    int choice = 0;
    
    do{
        printf("Select choice (1: First, 2: Second): ");
        scanf(" %d", &choice);                      // nothing done for now if entered entered in the input.
    }while(choice != 1 && choice != 2);
    char curr_turn = (choice == 1) ? 'p' : 'c';

    int running = 1;
    while (running){
        clearScreen();

        draw_grid(gameArr);
        
        int game_ended = (curr_turn == 'p') ? check_game_ended(playermoves, "PLAYER", computerturns, playerturns, winning_conditions) : 
                                              check_game_ended(computermoves, "COMPUTER", computerturns, playerturns, winning_conditions);
        

        if (!game_ended){
            if (curr_turn == 'c'){
                // computer's turn
                computerturns++;
                handle_computer_move(gameArr, computermoves, computerturns);
                curr_turn = 'p';
            }
            else {
                // player's turn
                playerturns++;
                handle_player_move(gameArr, playermoves, playerturns);
                curr_turn = 'c';
            }
        }
        else{
            running = 0;
        }
        
    }
    
    return 0;
}

void clearScreen(){

    #if defined(_WIN32) || defined(_WIN64)
        system("cls");
    //#else system("clear");
    
    #endif
}


int check_game_ended(int *movesarr, char *curr_player_label, int computerturns, int playerturns, int winning_conditions[][3]){
    // game could be tied
    // game could be won by x or o
    // no more tiles left

    int curr_turn = (computerturns > playerturns) ? computerturns : playerturns;
    
    for (int i = 0; i < 8; i ++){
        int sum = 0;
        for (int j = 0; j < 3; j++){
            int result = is_present(movesarr, winning_conditions[i][j], curr_turn);
            sum += result;
        }
        if (sum == 3){
            printf("\n\n%s WINS!!", curr_player_label);
            return 1;
        }
    }
    
    
    if (computerturns + playerturns == 9){
        // game has tied
        printf("\n\n it's a DRAW...\n");
        return 1;
    }

    return 0;

}

int is_present(int *arr, int num, int arrlength){
    for (int i = 0; i < arrlength; i++){
        if (arr[i] == num){
            return 1;
        }
    }
    return 0;
}


void handle_player_move(char *gameArr, int *playermoves, int playerturns){
    int choice = 0;
    

    int done = 0;

    while (!done){
        printf("Enter your box number: ");
        scanf(" %d", &choice);

        if (gameArr[choice - 1] != ' '){
            continue;
        }
        else{
            gameArr[choice - 1] = 'o';
            playermoves[playerturns - 1] = choice;
            done = 1;
        }
    }



}


void handle_computer_move(char *gameArr, int *computermoves, int computerturns){
    srand(time(NULL));
    

    int done = 0;

    while (!done){
        int randnum = (rand() % 9) + 1;
        if (gameArr[randnum - 1] != ' '){
            continue;
        }
        else{
            gameArr[randnum - 1] = 'x';
            computermoves[computerturns - 1] = randnum;
            done = 1;
        }
    }
}

void draw_grid(char *gameArr){
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", *gameArr, *(gameArr+1), *(gameArr+2));
    printf("     |     |     \n");
    printf("------------------\n");

    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", *(gameArr+3), *(gameArr+4), *(gameArr+5));
    printf("     |     |     \n");
    printf("------------------\n");

    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", *(gameArr+6), *(gameArr+7), *(gameArr+8));
    printf("     |     |     \n");
    
}






