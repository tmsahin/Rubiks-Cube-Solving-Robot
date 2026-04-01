#include <stdio.h>
#include <string.h>
#include "moves.h"
#include "apply_moves.h"
#include "solve_yellow_corners_pos.h"

/*
 * 3-cycle algoritmaları (F2L + yellow cross + edge alignment koruyan)
 * Her biri bir köşeyi sabit bırakıp diğer 3'ü cycle ediyor.
 * Her köşe için CW ve CCW varyant var.
 *
 *  Sabit DFL: "R' D L D' R D L' D'"  /  "B D' F' D B' D' F D"
 *  Sabit DFR: "B' D F D' B D F' D'"  /  "L D' R' D L' D' R D"
 *  Sabit DBL: "R D' L' D R' D' L D"  /  "F' D B D' F D B' D'"
 *  Sabit DBR: "L' D R D' L D R' D'"  /  "F D' B' D F' D' B D"
 */

static const char* ALGS[] = {
    "R' D L D' R D L' D'",
    "B D' F' D B' D' F D",
    "B' D F D' B D F' D'",
    "L D' R' D L' D' R D",
    "R D' L' D R' D' L D",
    "F' D B D' F D B' D'",
    "L' D R D' L D R' D'",
    "F D' B' D F' D' B D",
    NULL
};
#define NUM_ALGS 8

static int corner_has(char c[6][3][3], int f1,int r1,int c1,
                       int f2,int r2,int c2, int f3,int r3,int c3,
                       char t1, char t2, char t3) {
    char a = c[f1][r1][c1], b = c[f2][r2][c2], cc = c[f3][r3][c3];
    int used[3]={0}, m=0;
    char s1[3]={a,b,cc}, s2[3]={t1,t2,t3};
    for (int i=0;i<3;i++)
        for (int j=0;j<3;j++)
            if (!used[j] && s1[i]==s2[j]) { m++; used[j]=1; break; }
    return m==3;
}

static int all_corners_positioned(char c[6][3][3]) {
    if (!corner_has(c, 5,0,0, 2,2,0, 3,2,2, 'Y','G','O')) return 0;
    if (!corner_has(c, 5,0,2, 1,2,0, 2,2,2, 'Y','R','G')) return 0;
    if (!corner_has(c, 5,2,0, 3,2,0, 4,2,2, 'Y','O','B')) return 0;
    if (!corner_has(c, 5,2,2, 4,2,0, 1,2,2, 'Y','B','R')) return 0;
    return 1;
}

static int count_corners_positioned(char c[6][3][3]) {
    int n = 0;
    if (corner_has(c, 5,0,0, 2,2,0, 3,2,2, 'Y','G','O')) n++;
    if (corner_has(c, 5,0,2, 1,2,0, 2,2,2, 'Y','R','G')) n++;
    if (corner_has(c, 5,2,0, 3,2,0, 4,2,2, 'Y','O','B')) n++;
    if (corner_has(c, 5,2,2, 4,2,0, 1,2,2, 'Y','B','R')) n++;
    return n;
}

void solve_yellow_corners_pos(char cube[6][3][3]) {
    printf("\n=== STEP 6: YELLOW CORNERS POSITION ===\n");

    if (all_corners_positioned(cube)) {
        printf("  Already positioned!\n");
        printf("\n=== YELLOW CORNERS POSITION DONE ===\n\n");
        return;
    }

    for (int att = 0; att < 10; att++) {
        if (all_corners_positioned(cube)) break;

        int cur_n = count_corners_positioned(cube);
        printf("  Positioned: %d\n", cur_n);

        /* Her algoritmayı simüle et, en iyi sonucu seç */
        int best_a = 0, best_n = cur_n;
        char temp[6][3][3];

        for (int a = 0; a < NUM_ALGS; a++) {
            memcpy(temp, cube, sizeof(temp));
            apply_moves(temp, ALGS[a]);

            int n = count_corners_positioned(temp);
            if (n > best_n) {
                best_n = n;
                best_a = a;
            }
            if (n == 4) break;
        }

        if (best_n <= cur_n) {
            /* Hiçbiri ilerleme sağlamadı — durumu değiştir */
            best_a = att % NUM_ALGS;
        }

        printf("  Apply: %s\n", ALGS[best_a]);
        apply_moves(cube, ALGS[best_a]);
    }

    if (all_corners_positioned(cube))
        printf("\n=== YELLOW CORNERS POSITION DONE ===\n\n");
    else
        printf("\n=== YELLOW CORNERS POSITION FAILED ===\n\n");
}