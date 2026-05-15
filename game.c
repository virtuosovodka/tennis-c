#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"

void init_game(struct GameState *state, char *name1, char *name2){
    strcpy(state->player1.name, name1); 
    strcpy(state->player2.name, name2); 
    state->player1.gamesWon = 0;
    state->player1.points = 0;
    state->player2.gamesWon=0;
    state->player2.points = 0;
    state->head = NULL;
}

int award_point(struct GameState *state, int winner){
    //allocate a new node and perprend to list 
    //malloc int so it can be stored as void 
    struct PointNode *ptr = malloc(sizeof *ptr);
    int *w = malloc(sizeof(int));
    *w = winner;
    ptr->data = w; //store int pointer for generics
    ptr->next = state->head; //new node points to old head 
    state->head=ptr; //new node becomes head
    if (winner ==1){
        state->player1.points++;
    } else {
        state -> player2.points++;
    }

    if (state->player2.points >= 3 && state->player1.points >= 3){
        if (state->player2.points - state->player1.points == 0){
            printf("Deuce!\n");
            state->player1.points = 3;
            state->player2.points = 3;
        } else if (state->player1.points - state->player2.points == 1){
            printf("%s has advantage!\n", state->player1.name);
        } else if (state->player2.points - state->player1.points == 1){
            printf("%s has advantage!\n", state->player2.name);
        } else if (state->player2.points - state->player1.points >= 2){
            state -> player2.gamesWon++;
            state->player1.points=0;
            state->player2.points=0;
            printf("%s wins the game!\n", state->player2.name);
        } else if (state->player1.points - state->player2.points >= 2){
            state -> player1.gamesWon++;
            state->player1.points=0;
            state->player2.points=0;
            printf("%s wins the game!\n", state->player1.name);
        }  
    } else if (state->player1.points >= 4){
        state -> player1.gamesWon++;
        state->player1.points=0;
        state->player2.points=0;
        printf("%s wins the game!\n", state->player1.name);
    } else if (state->player2.points >= 4){
        state -> player2.gamesWon++;
        state->player1.points=0;
        state->player2.points=0;
        printf("%s wins the game!\n", state->player2.name);
    }

    if (state->player1.gamesWon >= 6 && (state->player1.gamesWon - state->player2.gamesWon >= 2)){
        printf("%s wins the set!\n", state->player1.name);
        return 1;
    } else if (state->player2.gamesWon >= 6 && (state->player2.gamesWon - state->player1.gamesWon >= 2)){
        printf("%s wins the set!\n", state->player2.name);
        return 1;
    }
    return 0;
    
}

//stupid french people
int point_display(int points){
    if (points ==0){
        return 0;
    } else if (points ==1){
        return 15;
    } else if (points ==2){
        return 30;
    } else if (points ==3){
        return 40;
    } 
    return 40;
}

//free memory 
void free_game(struct GameState *state){
    struct PointNode *current = state->head;
    while (current != NULL){
        struct PointNode *next = current->next;
        free(current->data);
        free(current);
        current = next;
    }
    state->head = NULL;
}