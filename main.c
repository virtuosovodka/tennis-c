
#include <stdio.h>
#include "game.h"
#include "io.h"

struct Command commands[] = {
    {'1', award_point},
    {'2', award_point},
};
//dispatch table, maps key presses to functions using function pinters, no long if/else chain, look up function, add new command only needs one line (not super useful in tennis cause only two players cause doubles is dumb)

int main(){

    char player1Name[50]; 
    char player2Name[50]; 

    printf("Enter player 1 name: ");
    scanf("%s", player1Name);

    // no & because array name is an address in C
    printf("Enter player 2 name: ");
    scanf("%s", player2Name);

    struct GameState state;
    init_game(&state, player1Name, player2Name);

    char entered;
    while (1){   
        int handled = 0;
        int match_over = 0;

        printf("Enter 1 if P1 won the point, 2 if P2 won the point, q to quit. ");
        scanf(" %c", &entered);
        if (entered =='q'){
            save_match(&state);
            save_match_binary(&state);
            match_over = 1;
            free_game(&state);
            break;
        }
        //walk the dispatch table looking for key, call function there
        for (int i = 0; i < 2; i++) {
            if (entered == commands[i].key) {
                int result = commands[i].handler(&state, entered - '0');
                if (result == 1) {
                    printf("Match over!\n");
                    save_match(&state);
                    save_match_binary(&state);
                    free_game(&state);
                    match_over = 1;
                }
                handled = 1;
                break;
            }
        }
        if (match_over) break;
        if (handled) {
            printf("Games: %d - %d | Points: %s: %d - %s: %d\n",
                state.player1.gamesWon, state.player2.gamesWon,
                state.player1.name, point_display(state.player1.points),
                state.player2.name, point_display(state.player2.points));
        } else if (entered != 'q') {
            printf("Invalid input.\n");
        }
    }

}

/*
if (entered =='1'){
            int result = award_point(&state, 1);
            if (result == 1) { 
                printf("Match over!\n"); 
                save_match(&state); 
                save_match_binary(&state);
                break; 
            }
            printf("Games: %d - %d | Points: %s: %d - %s: %d\n",
                state.player1.gamesWon, state.player2.gamesWon,
                state.player1.name, point_display(state.player1.points),
                state.player2.name, point_display(state.player2.points));
        } else if (entered =='2'){
            int result = award_point(&state, 2);
            if (result == 1) { 
                printf("Match over!\n"); 
                save_match(&state); 
                save_match_binary(&state);
                break; 
            }
            printf("Games: %d - %d | Points: %s: %d - %s: %d\n",
                state.player1.gamesWon, state.player2.gamesWon,
                state.player1.name, point_display(state.player1.points),
                state.player2.name, point_display(state.player2.points));
        } else */