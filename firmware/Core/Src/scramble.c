#include <stdio.h>
#include <stdlib.h>
#include "main.h"
#include "moves.h"
#include "scramble.h"
#include "apply_moves.h"

// ----------------------------------------------------
//  MOVE NAMES
// ----------------------------------------------------
static const char* move_names[] = {
    "U", "U'", "U2",
    "D", "D'", "D2",
    "L", "L'", "L2",
    "R", "R'", "R2",
    "F", "F'", "F2",
    "B", "B'", "B2"
};

// ----------------------------------------------------
//  SCRAMBLE RECORD
// ----------------------------------------------------
static int scramble_moves[100];
static int scramble_len = 0;

// ----------------------------------------------------
//  SCRAMBLE
// ----------------------------------------------------
void scramble_cube(char cube[6][3][3], int moves) {
    srand((unsigned int)HAL_GetTick());
    scramble_len = moves;

    printf("Scramble: ");

    for (int i = 0; i < moves; i++) {
        int m = rand() % 18;
        scramble_moves[i] = m;

        printf("%s ", move_names[m]);

        apply_move(cube, move_names[m]);
    }

    printf("\n\n");
}

// ----------------------------------------------------
//  SCRAMBLE UNDO (INVERSE TEST)
// ----------------------------------------------------
void undo_scramble(char cube[6][3][3]) {
    static const char* inverse_move_names[] = {
        "U'", "U", "U2",
        "D'", "D", "D2",
        "L'", "L", "L2",
        "R'", "R", "R2",
        "F'", "F", "F2",
        "B'", "B", "B2"
    };

    printf("Undo: ");

    for (int i = scramble_len - 1; i >= 0; i--) {
        int m = scramble_moves[i];
        printf("%s ", inverse_move_names[m]);
        apply_move(cube, inverse_move_names[m]);
    }

    printf("\n\n");
}