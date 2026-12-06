#include <stdio.h>
#include <string.h>
#include "moves.h"
#include "apply_moves.h"
#include "solve_yellow_edges.h"

static const char* ALGS[] = {
    "D2 R L R' L'",
    "F' D2 F D F' D F",
    "B D B' D B D2 B'",
    NULL
};

static int edges_aligned(char c[6][3][3]) {
    return c[2][2][1]=='G' && c[1][2][1]=='R' &&
           c[4][2][1]=='B' && c[3][2][1]=='O';
}

static int count_aligned(char c[6][3][3]) {
    int n = 0;
    if (c[2][2][1]=='G') n++;
    if (c[1][2][1]=='R') n++;
    if (c[4][2][1]=='B') n++;
    if (c[3][2][1]=='O') n++;
    return n;
}

void solve_yellow_edges(char cube[6][3][3]) {
    printf("\n=== STEP 5: YELLOW EDGE ALIGNMENT ===\n");

    /* First, align to the maximum using D */
    int best_init = 0, best_init_d = 0;
    {
        char temp[6][3][3];
        memcpy(temp, cube, sizeof(temp));
        for (int d = 0; d < 4; d++) {
            int n = count_aligned(temp);
            if (n > best_init) { best_init = n; best_init_d = d; }
            if (n == 4) break;
            rotate_D_cw(temp);
        }
    }
    if (best_init_d == 1) { apply_moves(cube, "D");  printf("  D\n"); }
    if (best_init_d == 2) { apply_moves(cube, "D2"); printf("  D2\n"); }
    if (best_init_d == 3) { apply_moves(cube, "D'"); printf("  D'\n"); }

    if (edges_aligned(cube)) {
        printf("  Already aligned!\n");
        printf("\n=== YELLOW EDGE ALIGNMENT DONE ===\n\n");
        return;
    }

    for (int att = 0; att < 10; att++) {
        if (edges_aligned(cube)) break;

        int cur_n = count_aligned(cube);
        printf("  Aligned: %d\n", cur_n);

        int best_d = 0, best_a = 0, best_n = cur_n;
        char temp[6][3][3], temp2[6][3][3];

        for (int d = 0; d < 4; d++) {
            for (int a = 0; ALGS[a]; a++) {
                memcpy(temp, cube, sizeof(temp));
                for (int i = 0; i < d; i++)
                    rotate_D_cw(temp);
                apply_moves_math(temp, ALGS[a]);

                /* Maximum alignment using D after the algorithm (without corrupting temp) */
                int max_n = 0;
                memcpy(temp2, temp, sizeof(temp2));
                for (int d2 = 0; d2 < 4; d2++) {
                    int n = count_aligned(temp2);
                    if (n > max_n) max_n = n;
                    if (n == 4) break;
                    rotate_D_cw(temp2);
                }

                if (max_n > best_n) {
                    best_n = max_n;
                    best_d = d;
                    best_a = a;
                }
                if (max_n == 4) goto found;
            }
        }
        found:

        if (best_n <= cur_n) {
            /* None of them made any progress — try any one of them to change the situation */
            best_d = 0;
            best_a = 1; /* Try the 3-cycle */
        }

        if (best_d == 1) { apply_moves(cube, "D");  printf("  D\n"); }
        if (best_d == 2) { apply_moves(cube, "D2"); printf("  D2\n"); }
        if (best_d == 3) { apply_moves(cube, "D'"); printf("  D'\n"); }

        printf("  Apply: %s\n", ALGS[best_a]);
        apply_moves(cube, ALGS[best_a]);

        /* Then, align to the maximum using D */
        int best_post = 0, best_post_d = 0;
        {
            char temp3[6][3][3];
            memcpy(temp3, cube, sizeof(temp3));
            for (int d = 0; d < 4; d++) {
                int n = count_aligned(temp3);
                if (n > best_post) { best_post = n; best_post_d = d; }
                if (n == 4) break;
                rotate_D_cw(temp3);
            }
        }
        if (best_post_d == 1) { apply_moves(cube, "D");  printf("  D\n"); }
        if (best_post_d == 2) { apply_moves(cube, "D2"); printf("  D2\n"); }
        if (best_post_d == 3) { apply_moves(cube, "D'"); printf("  D'\n"); }
    }

    if (edges_aligned(cube))
        printf("\n=== YELLOW EDGE ALIGNMENT DONE ===\n\n");
    else
        printf("\n=== YELLOW EDGE ALIGNMENT FAILED ===\n\n");
}