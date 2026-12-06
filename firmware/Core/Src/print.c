#include <stdio.h>
#include "print.h"

// ----------------------------------------------------
//   COLOURED SQUARE (WITH A NUMBER ON IT)
// ----------------------------------------------------
static const char* color_num(char face) {
    switch(face) {
        case 'W': return "\x1b[47m 0 \x1b[0m";       // White
        case 'R': return "\x1b[41m 1 \x1b[0m";       // Red
        case 'G': return "\x1b[42m 2 \x1b[0m";       // Green
        case 'O': return "\x1b[48;5;208m 3 \x1b[0m"; // Orange
        case 'B': return "\x1b[44m 4 \x1b[0m";       // Blue
        case 'Y': return "\x1b[43m 5 \x1b[0m";       // Yellow
        default:  return " ? ";
    }
}


// ----------------------------------------------------
//   6-SIDED CUBE: COLOURED AND NUMBERED PRINTING
// ----------------------------------------------------
void print_cube(char cube[6][3][3]) {

    // ---- UP ----
    for (int r=0; r<3; r++) {
        printf("          ");  // offset
        for (int c=0; c<3; c++)
            printf("%s", color_num(cube[0][r][c]));
        printf("\n");
    }
    printf("\n");

    // ---- LEFT, FRONT, RIGHT, BACK ----
    for (int r=0; r<3; r++) {

        // LEFT
        for (int c=0; c<3; c++)
            printf("%s", color_num(cube[3][r][c]));

        printf(" ");

        // FRONT
        for (int c=0; c<3; c++)
            printf("%s", color_num(cube[2][r][c]));

        printf(" ");

        // RIGHT
        for (int c=0; c<3; c++)
            printf("%s", color_num(cube[1][r][c]));

        printf(" ");

        // BACK
        for (int c=0; c<3; c++)
            printf("%s", color_num(cube[4][r][c]));

        printf("\n");
    }
    printf("\n");

    // ---- DOWN ----
    for (int r=0; r<3; r++) {
        printf("          ");
        for (int c=0; c<3; c++)
            printf("%s", color_num(cube[5][r][c]));
        printf("\n");
    }
}