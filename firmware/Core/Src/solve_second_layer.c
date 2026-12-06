#include <stdio.h>
#include <string.h>
#include "moves.h"
#include "apply_moves.h"
#include "solve_second_layer.h"

static const int down_edges[4][2][3] = {
    { {5,0,1}, {2,2,1} },  // 0: DF - side face = Front(2)
    { {5,1,2}, {1,2,1} },  // 1: DR - side face = Right(1)
    { {5,2,1}, {4,2,1} },  // 2: DB - side face = Back(4)
    { {5,1,0}, {3,2,1} },  // 3: DL - side face = Left(3)
};

// The side face of every Down position
static const int down_side_face[] = {2, 1, 4, 3}; // DF=Front, DR=Right, DB=Back, DL=Left

// The centre colour of each side face
static char center_of(int face) {
    switch(face) {
        case 2: return 'G';
        case 1: return 'R';
        case 4: return 'B';
        case 3: return 'O';
        default: return '?';
    }
}

// Down Position Index based on the colour of the side face
static int down_pos_of(int face) {
    switch(face) {
        case 2: return 0; // Front -> DF
        case 1: return 1; // Right -> DR
        case 4: return 2; // Back  -> DB
        case 3: return 3; // Left  -> DL
        default: return -1;
    }
}

typedef struct {
    char color1, color2;
    int mf1,mr1,mc1;
    int mf2,mr2,mc2;
    int face1, face2;
    const char* eject;
    /*
     * Insertion algorithms: in one of the Down positions below the target slot,
     * The side sticker aligns with the centre of the face.
     *
     * ins_from_f1: edge beneath face1 (Down pos = beneath face1), side sticker = colour1 = the colour of face1
     * ins_from_f2: edge beneath face2 (Down pos = beneath face2), side sticker = colour2 = the colour of face2
     *
     * Correct matching from the brute-force output:
     *   FR: face1=Front(2), face2=Right(1), color1=G, color2=R
     *     ins_from_f1: on edge DF, side=Front[2][1]=G -> DF flip=1 (D=R, Side=G)
     *     ins_from_f2: on edge DR, side=Right[2][1]=R -> DR flip=0 (D=G, Side=R)
     */
    const char* ins_from_f1;
    const char* ins_from_f2;
} ME;

static const ME me[4] = {
    // FR: Front[1][2]=G, Right[1][0]=R, face1=Front(2), face2=Right(1)
    // ins_from_f1: DF, flip=1 (D=R, Side=G): "R D2 B R' B' D2 R'"
    //   No! Let's take another look at the output:
    //   FR, DF, flip=1: D=R, Side=G -> "R D2 B R' B' D2 R'" and "F' D2 L' F' L D2 F"
    //   But does it protect this first layer? The test found that it does, yes.
    //   Wait – but this is the output of FR DF flip=1. Side = Front[2][1] = G. G = Front centre ✓
    // ins_from_f2: DR, flip=0 (D=G, Side=R): "R D2 B R B' D2 R'" and "F' D2 L' F L D2 F"
    //   Side = Right[2][1] = R. R = Right centre ✓
    { 'G','R',  2,1,2, 1,1,0,  2,1,
      "R D2 B R B' D2 R'",      // eject (from brute-force)
      "R D2 B R' B' D2 R'",     // ins_from_f1: DF flip=1 (side=G)
      "R D2 B R B' D2 R'"       // ins_from_f2: DR flip=0 (side=R)
    },

    // FL: Front[1][0]=G, Left[1][2]=O, face1=Front(2), face2=Left(3)
    // ins_from_f1: DF, flip=1 (D=O, Side=G): "R F2 D F D' F2 R'" and "F D2 R F R' D2 F'"
    //   Side=Front[2][1]=G. G=Front centre ✓
    // ins_from_f2: DL, flip=0 (D=G, Side=O): "F D2 R F' R' D2 F'" and "L' D2 B' L' B D2 L"
    //   Side=Left[2][1]=O. O=Centre of Left ✓
    { 'G','O',  2,1,0, 3,1,2,  2,3,
      "R F2 D F D' F2 R'",      // eject
      "F D2 R F R' D2 F'",      // ins_from_f1: DF flip=1 (side=G)
      "F D2 R F' R' D2 F'"      // ins_from_f2: DL flip=0 (side=O)
    },

    // BR: Back[1][0]=B, Right[1][2]=R, face1=Back(4), face2=Right(1)
    // ins_from_f1: DB, flip=1 (D=R, Side=B): "R' D2 F' R F D2 R" and "L B2 D B D' B2 L'"
    //   Side=Back[2][1]=B. B=Centre of Back ✓
    // ins_from_f2: DR, flip=0 (D=B, Side=R): "R' D2 F' R' F D2 R" and "F' R2 D' R' D R2 F"
    //   Side=Right[2][1]=R. R=Right centre ✓
    { 'B','R',  4,1,0, 1,1,2,  4,1,
      "R D R' D' B' D' B",      // eject
      "R' D2 F' R F D2 R",      // ins_from_f1: DB flip=1 (side=B)
      "R' D2 F' R' F D2 R"      // ins_from_f2: DR flip=0 (side=R)
    },

    // BL: Back[1][2]=B, Left[1][0]=O, face1=Back(4), face2=Left(3)
    // ins_from_f1: DB, flip=1 (D=O, Side=B): "R' B2 D' B' D B2 R" and "L D2 F L' F' D2 L'"
    //   Side=Back[2][1]=B. B=Centre of Back ✓
    // ins_from_f2: DL, flip=0 (D=B, Side=O): "F L2 D L D' L2 F'" and "L D2 F L F' D2 L'"
    //   Side=Left[2][1]=O. O=Centre of Left ✓
    { 'B','O',  4,1,2, 3,1,0,  4,3,
      "R' B2 D' B D B2 R",      // eject
      "R' B2 D' B' D B2 R",     // ins_from_f1: DB flip=1 (side=B)
      "L D2 F L F' D2 L'"       // ins_from_f2: DL flip=0 (side=O)
    },
};

static void align_down_edge(char cube[6][3][3], int from, int to) {
    int d = (to - from + 4) % 4;
    if (d == 1) { apply_moves(cube, "D");  printf("  D\n"); }
    if (d == 2) { apply_moves(cube, "D2"); printf("  D2\n"); }
    if (d == 3) { apply_moves(cube, "D'"); printf("  D'\n"); }
}

static int find_in_down(char cube[6][3][3], char c1, char c2, int *dp_out, char *side_out) {
    for (int dp = 0; dp < 4; dp++) {
        char d = cube[down_edges[dp][0][0]][down_edges[dp][0][1]][down_edges[dp][0][2]];
        char s = cube[down_edges[dp][1][0]][down_edges[dp][1][1]][down_edges[dp][1][2]];
        if ((d==c1 && s==c2) || (d==c2 && s==c1)) {
            *dp_out = dp;
            *side_out = s;
            return 1;
        }
    }
    return 0;
}

static int find_in_middle(char cube[6][3][3], char c1, char c2) {
    for (int i = 0; i < 4; i++) {
        char a = cube[me[i].mf1][me[i].mr1][me[i].mc1];
        char b = cube[me[i].mf2][me[i].mr2][me[i].mc2];
        if ((a==c1 && b==c2) || (a==c2 && b==c1))
            return i;
    }
    return -1;
}

static int is_edge_solved(char cube[6][3][3], int ei) {
    return cube[me[ei].mf1][me[ei].mr1][me[ei].mc1] == me[ei].color1 &&
           cube[me[ei].mf2][me[ei].mr2][me[ei].mc2] == me[ei].color2;
}

static void solve_one_edge(char cube[6][3][3], int ei) {
    printf("\nSolving %c-%c edge\n", me[ei].color1, me[ei].color2);

    if (is_edge_solved(cube, ei)) {
        printf("  Already solved!\n");
        return;
    }

    for (int att = 0; att < 20; att++) {
        if (is_edge_solved(cube, ei)) { printf("  Solved!\n"); return; }

        // Is it in Middle?
        int mid = find_in_middle(cube, me[ei].color1, me[ei].color2);
        if (mid >= 0) {
            printf("  In middle slot %d, eject: %s\n", mid, me[mid].eject);
            apply_moves(cube, me[mid].eject);
            continue;
        }

        // In Down
        int dp; char side;
        if (!find_in_down(cube, me[ei].color1, me[ei].color2, &dp, &side)) {
            printf("  ERROR: edge not found\n");
            return;
        }

        // Which face's centre does the colour of the side sticker match?
        // Align it with the bottom of that face, then apply the appropriate algorithm.
        if (side == me[ei].color1) {
            // side = colour1 = face1 colour
            // Move Edge to the face1 position (DF/DR/DB/DL)
            int target_dp = down_pos_of(me[ei].face1);
            align_down_edge(cube, dp, target_dp);
            printf("  Insert from %d (side=%c): %s\n", me[ei].face1, side, me[ei].ins_from_f1);
            apply_moves(cube, me[ei].ins_from_f1);
        } else if (side == me[ei].color2) {
            // side = colour2 = face2 colour
            int target_dp = down_pos_of(me[ei].face2);
            align_down_edge(cube, dp, target_dp);
            printf("  Insert from %d (side=%c): %s\n", me[ei].face2, side, me[ei].ins_from_f2);
            apply_moves(cube, me[ei].ins_from_f2);
        } else {
            // The side sticker does not match either colour1 or colour2
            // This shouldn't happen, but make the D move for safety's sake
            printf("  Unexpected side=%c, D\n", side);
            apply_moves(cube, "D");
        }
    }

    if (!is_edge_solved(cube, ei))
        printf("  WARNING: edge %d unsolved!\n", ei);
}

void solve_second_layer(char cube[6][3][3]) {
    printf("\n=== STEP 3: SECOND LAYER ===\n");

    for (int pass = 0; pass < 10; pass++) {
        int done = 1;
        for (int i = 0; i < 4; i++) {
            if (!is_edge_solved(cube, i)) {
                done = 0;
                solve_one_edge(cube, i);
            }
        }
        if (done) break;
    }

    int ok = 1;
    for (int i = 0; i < 4; i++)
        if (!is_edge_solved(cube, i)) { ok = 0; printf("  Edge %d FAILED\n", i); }

    printf(ok ? "\n=== SECOND LAYER DONE ===\n\n" : "\n=== SECOND LAYER FAILED ===\n\n");
}