#include <stdio.h>
#include "io.h"
#include <fcntl.h>
#include <unistd.h>

void save_match(struct GameState *state){
    FILE *file = fopen("match_log.txt", "w");

    if (file == NULL){
        printf("Error opening file!\n");
        return;
    }

    fprintf(file, "Match Summary\n");
    fprintf(file, "%s vs %s\n", state->player1.name, state->player2.name);
    fprintf(file, "%s won %d games\n", state->player1.name, state->player1.gamesWon);
    fprintf(file, "%s won %d games\n", state->player2.name, state->player2.gamesWon);
    
    struct PointNode *current = state->head;
    while (current!=NULL){
        fprintf(file, "%s won this point\n", 
            *(int *)current->data == 1 ? state->player1.name : state->player2.name);
        current = current->next;
    }

    fclose(file);
    printf("match saved to match_log.txt\n");

}

void save_match_binary(struct GameState *state){
    int fd = open("match_log.bin", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd == -1){
        printf("Error opening file!\n");
        return;
    }

    struct PointNode *current = state->head;
    while (current!=NULL){
        //write raw bytes using fcntl, cast voud to int to get value and dereference
        write(fd, &*(int *)current->data, sizeof(*(int *)current->data));
        current = current->next;
    }

    close(fd);
    printf("Binary log saved to match_log.bin");
}