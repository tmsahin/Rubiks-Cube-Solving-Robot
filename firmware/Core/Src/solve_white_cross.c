#include <stdio.h>
#include <string.h>
#include "moves.h"
#include "apply_moves.h"
#include "solve_white_cross.h"

typedef struct {
    int face1, row1, col1;
    int face2, row2, col2;
} EdgePos;

static const EdgePos all_edges[12] = {
    { 0,0,1,  4,0,1 },
    { 0,1,0,  3,0,1 },
    { 0,1,2,  1,0,1 },
    { 0,2,1,  2,0,1 },
    { 2,1,0,  3,1,2 },
    { 2,1,2,  1,1,0 },
    { 4,1,0,  1,1,2 },
    { 4,1,2,  3,1,0 },
    { 5,0,1,  2,2,1 },
    { 5,1,0,  3,2,1 },
    { 5,1,2,  1,2,1 },
    { 5,2,1,  4,2,1 },
};

typedef struct {
    int up_row, up_col;
    int adj_face;
    int adj_row, adj_col;
    char target_color;
} CrossTarget;

static const CrossTarget targets[4] = {
    { 0,1,  4, 0,1,  'B' },
    { 1,0,  3, 0,1,  'O' },
    { 1,2,  1, 0,1,  'R' },
    { 2,1,  2, 0,1,  'G' },
};

static const int cw_order[] = { 2, 1, 4, 3 };

static int cw_idx(int face) {
    for (int i = 0; i < 4; i++)
        if (cw_order[i] == face) return i;
    return -1;
}

static int cw_dist(int from, int to) {
    return (cw_idx(to) - cw_idx(from) + 4) % 4;
}

static int is_solved(char cube[6][3][3], int t) {
    return cube[0][targets[t].up_row][targets[t].up_col] == 'W' &&
           cube[targets[t].adj_face][targets[t].adj_row][targets[t].adj_col] == targets[t].target_color;
}

static int find_edge(char cube[6][3][3], char color, int *w_first) {
    for (int i = 0; i < 12; i++) {
        char c1 = cube[all_edges[i].face1][all_edges[i].row1][all_edges[i].col1];
        char c2 = cube[all_edges[i].face2][all_edges[i].row2][all_edges[i].col2];
        if (c1 == 'W' && c2 == color) { *w_first = 1; return i; }
        if (c2 == 'W' && c1 == color) { *w_first = 0; return i; }
    }
    return -1;
}

static void face_str(int face, const char* suffix, char* out) {
    switch (face) {
        case 2: out[0]='F'; break;
        case 1: out[0]='R'; break;
        case 4: out[0]='B'; break;
        case 3: out[0]='L'; break;
    }
    out[1] = '\0';
    if (suffix) strcat(out, suffix);
}

static int down_adj(int ei) {
    switch (ei) {
        case 8:  return 2;
        case 9:  return 3;
        case 10: return 1;
        case 11: return 4;
        default: return -1;
    }
}

static int up_adj(int ei) {
    switch (ei) {
        case 0: return 4;
        case 1: return 3;
        case 2: return 1;
        case 3: return 2;
        default: return -1;
    }
}

static void align_down(char cube[6][3][3], int from, int to) {
    int d = cw_dist(from, to);
    if (d == 1) { apply_moves(cube, "D");  printf("  D\n"); }
    if (d == 2) { apply_moves(cube, "D2"); printf("  D2\n"); }
    if (d == 3) { apply_moves(cube, "D'"); printf("  D'\n"); }
}

static void solve_one(char cube[6][3][3], int t) {
    char adj = targets[t].target_color;
    int tf = targets[t].adj_face;
    char mv[8];

    printf("\nSolving W-%c -> face %d\n", adj, tf);
    if (is_solved(cube, t)) { printf("  OK\n"); return; }

    for (int att = 0; att < 50; att++) {
        if (is_solved(cube, t)) { printf("  Solved!\n"); return; }

        int wf;
        int ei = find_edge(cube, adj, &wf);
        if (ei < 0) { printf("  ERROR\n"); return; }

        // ---------- UP LAYER (ei 0-3) ----------
        if (ei <= 3) {
            int a = up_adj(ei);
            if (wf) {
                face_str(a, "2", mv);
                printf("  Up(W on Up) wrong pos, %s\n", mv);
                apply_moves(cube, mv);
            } else {
                face_str(a, "", mv);
                printf("  Up(W on side %d) flipped, %s\n", a, mv);
                apply_moves(cube, mv);
            }
            continue;
        }

        // ---------- MIDDLE LAYER (ei 4-7) ----------
        if (ei <= 7) {
            const char* moves_wf1[] = { "L'", "R",  "R'", "L"  };
            const char* moves_wf0[] = { "F",  "F'", "B'", "B"  };
            const char* m = wf ? moves_wf1[ei-4] : moves_wf0[ei-4];
            printf("  Middle ei=%d wf=%d, %s\n", ei, wf, m);
            apply_moves(cube, m);
            continue;
        }

        // ---------- DOWN LAYER (ei 8-11) ----------
        {
            int ca = down_adj(ei);

            if (wf) {
                // W, on the Down face -> correct orientation, align + F2
                align_down(cube, ca, tf);
                face_str(tf, "2", mv);
                printf("  Down(W on Down) good, %s\n", mv);
                apply_moves(cube, mv);
            } else {
                // W on its side -> flipped
                // Simply rotate the side face in a single movement -> it moves to the edge middle
                // The next iteration handles the middle case
                //
                // Edge positions and which moves take you to the middle:
                //   DF (ei=8, ca=Front=2): edge Down[0][1] and Front[2][1]
                //   DL (ei=9, ca=Left=3): edge Down[1][0] and Left[2][1]
                //   DR (ei=10, ca=Right=1): edge Down[1][2] and Right[2][1]
                //   DB (ei=11, ca=Back=4):  edge Down[2][1] and Back[2][1]
                //
                // When rotating the side face (ca) CW:
                //   Side[2][1] face rot CW -> Side[1][2] (middle-right edge)
                //   This moves the edge to the middle.
                //
                // WE DON'T ALIGN IT! Because if we align it, another edge might
                // get out of place. Wherever the edge is, we rotate the side
                // face there. This brings the edge out to the middle. Then the
                // middle case finds it and moves it downwards. When it reaches
                // the bottom, there's a chance it will arrive with the correct
                // orientation. If it doesn't, we bring it back up to the middle
                // and try again — but as it will take a different route, it
                // will eventually be solved.
                //
                // NOTE: We are only rotating the side face (ca); we are not
                // moving it with D, nor are we undoing the move. This is a
                // SINGLE-MOVE operation.
                face_str(ca, "", mv);
                printf("  Down(W on side %d) flip, %s\n", ca, mv);
                apply_moves(cube, mv);
            }
        }
    }

    if (!is_solved(cube, t))
        printf("  WARNING: edge %d unsolved!\n", t);
}

void solve_white_cross(char cube[6][3][3]) {
    printf("\n=== STEP 1: WHITE CROSS ===\n");

    for (int pass = 0; pass < 10; pass++) {
        int done = 1;
        for (int t = 0; t < 4; t++) {
            if (!is_solved(cube, t)) {
                done = 0;
                solve_one(cube, t);
            }
        }
        if (done) break;
    }

    int ok = 1;
    for (int t = 0; t < 4; t++)
        if (!is_solved(cube, t)) { ok = 0; printf("  Edge %d FAILED\n", t); }

    printf(ok ? "\n=== WHITE CROSS DONE ===\n\n" : "\n=== WHITE CROSS FAILED ===\n\n");
}