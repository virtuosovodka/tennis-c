//header file, blueprint for code 

#ifndef GAME_H

#define GAME_H

struct Player {
    char name[50];
    int points;
    int gamesWon;
};

struct PointNode {
    void *data; //prev: 1 or 2 for which player 
    //void pointer can store any types, lowk we just use for 1 and 2
    //cast back to uint when reading it, type casting yahoo 
    struct PointNode *next; // asterisk means pointer
};

struct GameState {
    struct Player player1;
    struct Player player2;
    struct PointNode *head; // asterisk means pointer
};

struct Command {
    char key; //function pointer stores function that takes gamestate and int and return int, uses dispatch table to call functions without endless if/else as prev
    int (*handler)(struct GameState *, int);
};



void init_game(struct GameState *state, char *name1, char *name2);
int award_point(struct GameState *state, int winner);
int point_display(int points);
void free_game(struct GameState *state);
#endif