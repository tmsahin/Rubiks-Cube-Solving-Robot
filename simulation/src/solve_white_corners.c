#include <stdio.h>
#include <string.h>
#include "moves.h"
#include "apply_moves.h"
#include "solve_white_corners.h"

typedef struct {
    int f1, r1, c1;
    int f2, r2, c2;
    int f3, r3, c3;
} CornerPos;

static const CornerPos all_corners[8] = {
    { 0,0,0,  4,0,2,  3,0,0 },  // 0: UBL
    { 0,0,2,  1,0,2,  4,0,0 },  // 1: UBR
    { 0,2,0,  3,0,2,  2,0,0 },  // 2: UFL
    { 0,2,2,  2,0,2,  1,0,0 },  // 3: UFR
    { 5,0,0,  2,2,0,  3,2,2 },  // 4: DFL
    { 5,0,2,  1,2,0,  2,2,2 },  // 5: DFR
    { 5,2,0,  3,2,0,  4,2,2 },  // 6: DBL
    { 5,2,2,  4,2,0,  1,2,2 },  // 7: DBR
};

typedef struct {
    char colors[3];
    int up_idx;
    int down_idx;
    const char* eject;
    const char* insert_a;  // W on Down face
    const char* insert_b;  // W on side2
    const char* insert_c;  // W on side3
} CornerTarget;

static const CornerTarget targets[4] = {
    { {'W','B','O'}, 0, 6, "L' D L",  "L' B' L2 B L",  "L' D' L",  "B D B'"  },  // UBL
    { {'W','R','B'}, 1, 7, "R D R'",  "R B R2 B' R'",   "B' D' B",  "R D R'"  },  // UBR
    { {'W','O','G'}, 2, 4, "F' D F",  "F' L' F2 L F",  "F' D' F",  "L D L'"  },  // UFL
    { {'W','G','R'}, 3, 5, "R' D R",  "R' F' R2 F R",  "R' D' R",  "F D F'"  },  // UFR
};

static const int d_order[] = {4, 5, 7, 6};

static int corner_has_colors(char cube[6][3][3], int ci, char c1, char c2, char c3) {
    char a = cube[all_corners[ci].f1][all_corners[ci].r1][all_corners[ci].c1];
    char b = cube[all_corners[ci].f2][all_corners[ci].r2][all_corners[ci].c2];
    char c = cube[all_corners[ci].f3][all_corners[ci].r3][all_corners[ci].c3];
    int found = 0, used[3] = {0};
    char s1[3] = {a,b,c}, s2[3] = {c1,c2,c3};
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (!used[j] && s1[i] == s2[j]) { found++; used[j]=1; break; }
    return found == 3;
}

static int is_corner_solved(char cube[6][3][3], int t) {
    int ci = targets[t].up_idx;
    return cube[all_corners[ci].f1][all_corners[ci].r1][all_corners[ci].c1] == 'W' &&
           cube[all_corners[ci].f2][all_corners[ci].r2][all_corners[ci].c2] == targets[t].colors[1] &&
           cube[all_corners[ci].f3][all_corners[ci].r3][all_corners[ci].c3] == targets[t].colors[2];
}

static int find_corner(char cube[6][3][3], int t) {
    for (int i = 0; i < 8; i++)
        if (corner_has_colors(cube, i, targets[t].colors[0], targets[t].colors[1], targets[t].colors[2]))
            return i;
    return -1;
}

static void align_down_corner(char cube[6][3][3], int from_slot, int to_slot) {
    int fi = -1, ti = -1;
    for (int i = 0; i < 4; i++) {
        if (d_order[i] == from_slot) fi = i;
        if (d_order[i] == to_slot) ti = i;
    }
    int d = (ti - fi + 4) % 4;
    if (d == 1) { apply_moves(cube, "D");  printf("  D\n"); }
    if (d == 2) { apply_moves(cube, "D2"); printf("  D2\n"); }
    if (d == 3) { apply_moves(cube, "D'"); printf("  D'\n"); }
}

static int get_orientation(char cube[6][3][3], int down_idx) {
    if (cube[all_corners[down_idx].f1][all_corners[down_idx].r1][all_corners[down_idx].c1] == 'W')
        return 0;
    if (cube[all_corners[down_idx].f2][all_corners[down_idx].r2][all_corners[down_idx].c2] == 'W')
        return 1;
    if (cube[all_corners[down_idx].f3][all_corners[down_idx].r3][all_corners[down_idx].c3] == 'W')
        return 2;
    return -1;
}

static void solve_one_corner(char cube[6][3][3], int t) {
    printf("\nSolving corner W-%c-%c -> %s\n",
           targets[t].colors[1], targets[t].colors[2],
           t==0?"UBL":t==1?"UBR":t==2?"UFL":"UFR");

    if (is_corner_solved(cube, t)) {
        printf("  Already solved!\n");
        return;
    }

    for (int att = 0; att < 30; att++) {
        if (is_corner_solved(cube, t)) { printf("  Solved!\n"); return; }

        int ci = find_corner(cube, t);
        if (ci < 0) { printf("  ERROR\n"); return; }

        // ---- UP LAYER ----
        if (ci <= 3) {
            int eject_t = -1;
            for (int i = 0; i < 4; i++)
                if (targets[i].up_idx == ci) { eject_t = i; break; }

            if (eject_t >= 0) {
                printf("  Up slot %d, eject: %s\n", ci, targets[eject_t].eject);
                apply_moves(cube, targets[eject_t].eject);
            }
            continue;
        }

        // ---- DOWN LAYER ----
        {
            int to_slot = targets[t].down_idx;
            align_down_corner(cube, ci, to_slot);

            int ori = get_orientation(cube, to_slot);
            const char* alg;
            switch (ori) {
                case 0: alg = targets[t].insert_a; break;
                case 1: alg = targets[t].insert_b; break;
                case 2: alg = targets[t].insert_c; break;
                default: alg = targets[t].insert_a; break;
            }

            printf("  Insert orient %c: %s\n", 'A'+ori, alg);
            apply_moves(cube, alg);
        }
    }

    if (!is_corner_solved(cube, t))
        printf("  WARNING: corner %d unsolved!\n", t);
}

void solve_white_corners(char cube[6][3][3]) {
    printf("\n=== STEP 2: WHITE CORNERS ===\n");

    for (int pass = 0; pass < 10; pass++) {
        int done = 1;
        for (int t = 0; t < 4; t++) {
            if (!is_corner_solved(cube, t)) {
                done = 0;
                solve_one_corner(cube, t);
            }
        }
        if (done) break;
    }

    int ok = 1;
    for (int t = 0; t < 4; t++)
        if (!is_corner_solved(cube, t)) { ok = 0; printf("  Corner %d FAILED\n", t); }

    printf(ok ? "\n=== WHITE CORNERS DONE ===\n\n" : "\n=== WHITE CORNERS FAILED ===\n\n");
}