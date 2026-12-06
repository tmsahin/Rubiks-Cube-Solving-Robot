#include <string.h>
#include <stdio.h>
#include "moves.h"
#include "cube_executor.h"

/*
 * Performs a single movement
 * move: "U", "R'", "F2" and so on
 */
void apply_move(char cube[6][3][3], const char* move) {

    if (strcmp(move, "U") == 0) {
        rotate_U_cw(cube);
    }
    else if (strcmp(move, "U'") == 0) {
        rotate_U_ccw(cube);
    }
    else if (strcmp(move, "U2") == 0) {
        rotate_U_cw(cube);
        rotate_U_cw(cube);
    }

    else if (strcmp(move, "D") == 0) {
        rotate_D_cw(cube);
    }
    else if (strcmp(move, "D'") == 0) {
        rotate_D_ccw(cube);
    }
    else if (strcmp(move, "D2") == 0) {
        rotate_D_cw(cube);
        rotate_D_cw(cube);
    }

    else if (strcmp(move, "L") == 0) {
        rotate_L_cw(cube);
    }
    else if (strcmp(move, "L'") == 0) {
        rotate_L_ccw(cube);
    }
    else if (strcmp(move, "L2") == 0) {
        rotate_L_cw(cube);
        rotate_L_cw(cube);
    }

    else if (strcmp(move, "R") == 0) {
        rotate_R_cw(cube);
    }
    else if (strcmp(move, "R'") == 0) {
        rotate_R_ccw(cube);
    }
    else if (strcmp(move, "R2") == 0) {
        rotate_R_cw(cube);
        rotate_R_cw(cube);
    }

    else if (strcmp(move, "F") == 0) {
        rotate_F_cw(cube);
    }
    else if (strcmp(move, "F'") == 0) {
        rotate_F_ccw(cube);
    }
    else if (strcmp(move, "F2") == 0) {
        rotate_F_cw(cube);
        rotate_F_cw(cube);
    }

    else if (strcmp(move, "B") == 0) {
        rotate_B_cw(cube);
    }
    else if (strcmp(move, "B'") == 0) {
        rotate_B_ccw(cube);
    }
    else if (strcmp(move, "B2") == 0) {
        rotate_B_cw(cube);
        rotate_B_cw(cube);
    }
    execute_motor_move(move);
}


/*
 * Performs more than one movement
 * sequence: "U R U' R' F2"
 */
void apply_moves(char cube[6][3][3], const char* sequence) {

    char buffer[256];
    strcpy(buffer, sequence);   // A copy for strtok

    char* token = strtok(buffer, " ");

    while (token != NULL) {
        apply_move(cube, token);
        token = strtok(NULL, " ");
    }
}

static void apply_move_math(char cube[6][3][3], const char* move) {
    if (strcmp(move, "U") == 0) {
        rotate_U_cw(cube);
    } else if (strcmp(move, "U'") == 0) {
        rotate_U_ccw(cube);
    } else if (strcmp(move, "U2") == 0) {
        rotate_U_cw(cube);
        rotate_U_cw(cube);
    } else if (strcmp(move, "D") == 0) {
        rotate_D_cw(cube);
    } else if (strcmp(move, "D'") == 0) {
        rotate_D_ccw(cube);
    } else if (strcmp(move, "D2") == 0) {
        rotate_D_cw(cube);
        rotate_D_cw(cube);
    } else if (strcmp(move, "L") == 0) {
        rotate_L_cw(cube);
    } else if (strcmp(move, "L'") == 0) {
        rotate_L_ccw(cube);
    } else if (strcmp(move, "L2") == 0) {
        rotate_L_cw(cube);
        rotate_L_cw(cube);
    } else if (strcmp(move, "R") == 0) {
        rotate_R_cw(cube);
    } else if (strcmp(move, "R'") == 0) {
        rotate_R_ccw(cube);
    } else if (strcmp(move, "R2") == 0) {
        rotate_R_cw(cube);
        rotate_R_cw(cube);
    } else if (strcmp(move, "F") == 0) {
        rotate_F_cw(cube);
    } else if (strcmp(move, "F'") == 0) {
        rotate_F_ccw(cube);
    } else if (strcmp(move, "F2") == 0) {
        rotate_F_cw(cube);
        rotate_F_cw(cube);
    } else if (strcmp(move, "B") == 0) {
        rotate_B_cw(cube);
    } else if (strcmp(move, "B'") == 0) {
        rotate_B_ccw(cube);
    } else if (strcmp(move, "B2") == 0) {
        rotate_B_cw(cube);
        rotate_B_cw(cube);
    }
}

void apply_moves_math(char cube[6][3][3], const char* sequence) {
    char buffer[256];
    strcpy(buffer, sequence);   // A copy for strtok

    char* token = strtok(buffer, " ");

    while (token != NULL) {
        apply_move_math(cube, token);
        token = strtok(NULL, " ");
    }
}