#include "moves.h"

// =======================
//      U (CW) MOVE
// =======================
void rotate_U_cw(char cube[6][3][3]) {

    // First loop for temp, second loop to update cube
    char temp[3][3];
    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            temp[c][2-r] = cube[0][r][c];

    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            cube[0][r][c] = temp[r][c];

    char tmpCol[3];
    for (int i=0; i<3; i++)
        tmpCol[i] = cube[2][0][i];

    for (int i=0; i<3; i++)
        cube[2][0][i] = cube[1][0][i];

    for (int i=0; i<3; i++)
        cube[1][0][i] = cube[4][0][i];

    for (int i=0; i<3; i++)
        cube[4][0][i] = cube[3][0][i];

    for (int i=0; i<3; i++)
        cube[3][0][i] = tmpCol[i];
}

// =======================
//     U' (CCW) MOVE
// =======================
void rotate_U_ccw(char cube[6][3][3]) {
    char temp[3][3];
    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            temp[2-c][r] = cube[0][r][c];

    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            cube[0][r][c] = temp[r][c];

    char tmpCol[3];
    for (int i=0; i<3; i++)
        tmpCol[i] = cube[3][0][i];

    for (int i=0; i<3; i++)
        cube[3][0][i] = cube[4][0][i];

    for (int i=0; i<3; i++)
        cube[4][0][i] = cube[1][0][i];

    for (int i=0; i<3; i++)
        cube[1][0][i] = cube[2][0][i];

    for (int i=0; i<3; i++)
        cube[2][0][i] = tmpCol[i];
}

// =======================
//     D (CW) MOVE
// =======================

void rotate_D_cw(char cube[6][3][3]) {
    char temp[3][3];
    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            temp[c][2-r] = cube[5][r][c];

    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            cube[5][r][c] = temp[r][c];

    char tmpCol[3];
    for (int i=0; i<3; i++)
        tmpCol[i] = cube[3][2][i];

    for (int i=0; i<3; i++)
        cube[3][2][i] = cube[4][2][i];

    for (int i=0; i<3; i++)
        cube[4][2][i] = cube[1][2][i];

    for (int i=0; i<3; i++)
        cube[1][2][i] = cube[2][2][i];

    for (int i=0; i<3; i++)
        cube[2][2][i] = tmpCol[i];
}

// =======================
//     D' (CCW) MOVE
// =======================
void rotate_D_ccw(char cube[6][3][3]) {
    char temp[3][3];
    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            temp[2-c][r] = cube[5][r][c];

    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            cube[5][r][c] = temp[r][c];

    char tmpCol[3];
    for (int i=0; i<3; i++)
        tmpCol[i] = cube[2][2][i];

    for (int i=0; i<3; i++)
        cube[2][2][i] = cube[1][2][i];

    for (int i=0; i<3; i++)
        cube[1][2][i] = cube[4][2][i];

    for (int i=0; i<3; i++)
        cube[4][2][i] = cube[3][2][i];

    for (int i=0; i<3; i++)
        cube[3][2][i] = tmpCol[i];
}

// =======================
//     L (CW) MOVE
// =======================
void rotate_L_cw(char cube[6][3][3]) {
    char temp[3][3];
    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            temp[c][2-r] = cube[3][r][c];

    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            cube[3][r][c] = temp[r][c];

    char tmpRow[3];
    for (int i=0; i<3; i++)
        tmpRow[i] = cube[0][i][0];

    for (int i=0; i<3; i++)
        cube[0][i][0] = cube[4][2-i][2];

    for (int i=0; i<3; i++)
        cube[4][2-i][2] = cube[5][i][0];

    for (int i=0; i<3; i++)
        cube[5][i][0] = cube[2][i][0];

    for (int i=0; i<3; i++)
        cube[2][i][0] = tmpRow[i];
}

// =======================
//     L' (CCW) MOVE
// =======================
void rotate_L_ccw(char cube[6][3][3]) {
    char temp[3][3];
    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            temp[2-c][r] = cube[3][r][c];

    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            cube[3][r][c] = temp[r][c];

    char tmpRow[3];
    for (int i=0; i<3; i++)
        tmpRow[i] = cube[0][i][0];

    for (int i=0; i<3; i++)
        cube[0][i][0] = cube[2][i][0];

    for (int i=0; i<3; i++)
        cube[2][i][0] = cube[5][i][0];

    for (int i=0; i<3; i++)
        cube[5][i][0] = cube[4][2-i][2];

    for (int i=0; i<3; i++)
        cube[4][2-i][2] = tmpRow[i];
}

// =======================
//     R (CW) MOVE
// =======================
void rotate_R_cw(char cube[6][3][3]) {
    char temp[3][3];
    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            temp[c][2-r] = cube[1][r][c];

    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            cube[1][r][c] = temp[r][c];

    char tmpRow[3];
    for (int i=0; i<3; i++)
        tmpRow[i] = cube[0][i][2];

    for (int i=0; i<3; i++)
        cube[0][i][2] = cube[2][i][2];

    for (int i=0; i<3; i++)
        cube[2][i][2] = cube[5][i][2];

    for (int i=0; i<3; i++)
        cube[5][i][2] = cube[4][2-i][0];

    for (int i=0; i<3; i++)
        cube[4][2-i][0] = tmpRow[i];
}

// =======================
//     R' (CCW) MOVE
// =======================
void rotate_R_ccw(char cube[6][3][3]) {
    char temp[3][3];
    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            temp[2-c][r] = cube[1][r][c];

    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            cube[1][r][c] = temp[r][c];

    char tmpRow[3];
    for (int i=0; i<3; i++)
        tmpRow[i] = cube[0][i][2];

    for (int i=0; i<3; i++)
        cube[0][i][2] = cube[4][2-i][0];

    for (int i=0; i<3; i++)
        cube[4][2-i][0] = cube[5][i][2];

    for (int i=0; i<3; i++)
        cube[5][i][2] = cube[2][i][2];

    for (int i=0; i<3; i++)
        cube[2][i][2] = tmpRow[i];
}

// =======================
//     F (CW) MOVE
// =======================
void rotate_F_cw(char cube[6][3][3]) {
    char temp[3][3];
    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            temp[c][2-r] = cube[2][r][c];

    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            cube[2][r][c] = temp[r][c];

    char tmp[3];
    for (int i=0; i<3; i++)
        tmp[i] = cube[0][2][i];

    for (int i=0; i<3; i++)
        cube[0][2][i] = cube[3][2-i][2];

    for (int i=0; i<3; i++)
        cube[3][i][2] = cube[5][0][i];

    for (int i=0; i<3; i++)
        cube[5][0][i] = cube[1][2-i][0];

    for (int i=0; i<3; i++)
        cube[1][i][0] = tmp[i];
}

// =======================
//     F' (CCW) MOVE
// =======================
void rotate_F_ccw(char cube[6][3][3]) {
    char temp[3][3];
    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            temp[2-c][r] = cube[2][r][c];

    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            cube[2][r][c] = temp[r][c];

    char tmp[3];
    for (int i=0; i<3; i++)
        tmp[i] = cube[0][2][2-i];

    for (int i=0; i<3; i++)
        cube[0][2][i] = cube[1][i][0];

    for (int i=0; i<3; i++)
        cube[1][i][0] = cube[5][0][2-i];

    for (int i=0; i<3; i++)
        cube[5][0][i] = cube[3][i][2];

    for (int i=0; i<3; i++)
        cube[3][i][2] = tmp[i];
}

// =======================
//     B (CW) MOVE
// =======================
void rotate_B_cw(char cube[6][3][3]) {
    char temp[3][3];
    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            temp[c][2-r] = cube[4][r][c];

    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            cube[4][r][c] = temp[r][c];

    char tmp[3];
    for (int i=0; i<3; i++)
        tmp[i] = cube[0][0][2-i];

    for (int i=0; i<3; i++)
        cube[0][0][i] = cube[1][i][2];

    for (int i=0; i<3; i++)
        cube[1][i][2] = cube[5][2][2-i];

    for (int i=0; i<3; i++)
        cube[5][2][2-i] = cube[3][2-i][0];

    for (int i=0; i<3; i++)
        cube[3][i][0] = tmp[i];
}



// =======================
//     B' (CCW) MOVE
// =======================
void rotate_B_ccw(char cube[6][3][3]) {
    char temp[3][3];
    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            temp[2-c][r] = cube[4][r][c];

    for (int r=0; r<3; r++)
        for (int c=0; c<3; c++)
            cube[4][r][c] = temp[r][c];

    char tmp[3];
    for (int i=0; i<3; i++)
        tmp[i] = cube[0][0][i];

    for (int i=0; i<3; i++)
        cube[0][0][i] = cube[3][2-i][0];

    for (int i=0; i<3; i++)
        cube[3][i][0] = cube[5][2][i];

    for (int i=0; i<3; i++)
        cube[5][2][2-i] = cube[1][i][2];

    for (int i=0; i<3; i++)
        cube[1][i][2] = tmp[i];
}




