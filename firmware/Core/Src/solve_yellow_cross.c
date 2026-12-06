#include <stdio.h>
#include <string.h>
#include "moves.h"
#include "apply_moves.h"
#include "solve_yellow_cross.h"

/* Algorithms that preserve the F2L and form a yellow cross when applied three times */
static const char* ALGS[] = {
    "F' R' D' R D F",
    "F' D' R' D R F",
    "R D F D' F' R'",
    "B D R D' R' B'",
    "F L D L' D' F'",
    "B' L' D' L D B",
    NULL
};

static int is_yellow_cross(char cube[6][3][3]) {
    return cube[5][0][1]=='Y' && cube[5][1][0]=='Y' &&
           cube[5][1][2]=='Y' && cube[5][2][1]=='Y';
}

static int count_yellow_edges(char cube[6][3][3]) {
    int n = 0;
    if (cube[5][0][1]=='Y') n++;
    if (cube[5][1][0]=='Y') n++;
    if (cube[5][1][2]=='Y') n++;
    if (cube[5][2][1]=='Y') n++;
    return n;
}

void solve_yellow_cross(char cube[6][3][3]) {
    printf("\n=== STEP 4: YELLOW CROSS ===\n");

    if (is_yellow_cross(cube)) {
        printf("  Already done!\n");
        printf("\n=== YELLOW CROSS DONE ===\n\n");
        return;
    }

    for (int att = 0; att < 15; att++) {
        if (is_yellow_cross(cube)) break;

        int n = count_yellow_edges(cube);
        printf("  Yellow edges: %d\n", n);

        /* Try every D alignment × every algorithm, and select the best result */
        int best_d = 0, best_a = 0, best_n = n;
        char temp[6][3][3];

        for (int d = 0; d < 4; d++) {
            for (int a = 0; ALGS[a]; a++) {
                memcpy(temp, cube, sizeof(temp));
                for (int i = 0; i < d; i++)
                    rotate_D_cw(temp);
                apply_moves_math(temp, ALGS[a]);

                int new_n = count_yellow_edges(temp);
                if (new_n > best_n) {
                    best_n = new_n;
                    best_d = d;
                    best_a = a;
                }
                if (is_yellow_cross(temp)) {
                    best_d = d;
                    best_a = a;
                    best_n = 4;
                    goto found;
                }
            }
        }
        found:

        if (best_n <= n && best_n < 4) {
            /* None of the combinations produced any progress — try any one of them, and the situation will change */
            best_d = 0;
            best_a = 0;
        }

        if (best_d == 1) { apply_moves(cube, "D");  printf("  D\n"); }
        if (best_d == 2) { apply_moves(cube, "D2"); printf("  D2\n"); }
        if (best_d == 3) { apply_moves(cube, "D'"); printf("  D'\n"); }

        printf("  Apply: %s\n", ALGS[best_a]);
        apply_moves(cube, ALGS[best_a]);
    }

    if (is_yellow_cross(cube))
        printf("\n=== YELLOW CROSS DONE ===\n\n");
    else
        printf("\n=== YELLOW CROSS FAILED ===\n\n");
}