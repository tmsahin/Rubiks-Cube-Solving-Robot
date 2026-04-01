#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "moves.h"
#include "scramble.h"

// ----------------------------------------------------
//  MOVE İSİMLERİ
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
//  SCRAMBLE KAYDI
// ----------------------------------------------------
static int scramble_moves[100];
static int scramble_len = 0;

// ----------------------------------------------------
//  SCRAMBLE
// ----------------------------------------------------
void scramble_cube(char cube[6][3][3], int moves) {
    srand((unsigned int)time(NULL));
    scramble_len = moves;

    printf("Scramble: ");

    for (int i = 0; i < moves; i++) {
        int m = rand() % 18;
        scramble_moves[i] = m;

        printf("%s ", move_names[m]);

        switch (m) {
            case 0:  rotate_U_cw(cube); break;
            case 1:  rotate_U_ccw(cube); break;
            case 2:  rotate_U_cw(cube); rotate_U_cw(cube); break;

            case 3:  rotate_D_cw(cube); break;
            case 4:  rotate_D_ccw(cube); break;
            case 5:  rotate_D_cw(cube); rotate_D_cw(cube); break;

            case 6:  rotate_L_cw(cube); break;
            case 7:  rotate_L_ccw(cube); break;
            case 8:  rotate_L_cw(cube); rotate_L_cw(cube); break;

            case 9:  rotate_R_cw(cube); break;
            case 10: rotate_R_ccw(cube); break;
            case 11: rotate_R_cw(cube); rotate_R_cw(cube); break;

            case 12: rotate_F_cw(cube); break;
            case 13: rotate_F_ccw(cube); break;
            case 14: rotate_F_cw(cube); rotate_F_cw(cube); break;

            case 15: rotate_B_cw(cube); break;
            case 16: rotate_B_ccw(cube); break;
            case 17: rotate_B_cw(cube); rotate_B_cw(cube); break;
        }
    }

    printf("\n\n");
}

// ----------------------------------------------------
//  SCRAMBLE GERİ AL (INVERSE TEST)
// ----------------------------------------------------
void undo_scramble(char cube[6][3][3]) {
    printf("Undo: ");

    for (int i = scramble_len - 1; i >= 0; i--) {
        int m = scramble_moves[i];

        switch (m) {
            case 0:  rotate_U_ccw(cube); printf("U' "); break;
            case 1:  rotate_U_cw(cube);  printf("U ");  break;
            case 2:  rotate_U_cw(cube); rotate_U_cw(cube); printf("U2 "); break;

            case 3:  rotate_D_ccw(cube); printf("D' "); break;
            case 4:  rotate_D_cw(cube);  printf("D ");  break;
            case 5:  rotate_D_cw(cube); rotate_D_cw(cube); printf("D2 "); break;

            case 6:  rotate_L_ccw(cube); printf("L' "); break;
            case 7:  rotate_L_cw(cube);  printf("L ");  break;
            case 8:  rotate_L_cw(cube); rotate_L_cw(cube); printf("L2 "); break;

            case 9:  rotate_R_ccw(cube); printf("R' "); break;
            case 10: rotate_R_cw(cube);  printf("R ");  break;
            case 11: rotate_R_cw(cube); rotate_R_cw(cube); printf("R2 "); break;

            case 12: rotate_F_ccw(cube); printf("F' "); break;
            case 13: rotate_F_cw(cube);  printf("F ");  break;
            case 14: rotate_F_cw(cube); rotate_F_cw(cube); printf("F2 "); break;

            case 15: rotate_B_ccw(cube); printf("B' "); break;
            case 16: rotate_B_cw(cube);  printf("B ");  break;
            case 17: rotate_B_cw(cube); rotate_B_cw(cube); printf("B2 "); break;
        }
    }

    printf("\n\n");
}