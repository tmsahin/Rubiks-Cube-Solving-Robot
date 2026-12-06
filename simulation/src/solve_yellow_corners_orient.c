#include <stdio.h>
#include <string.h>
#include "moves.h"
#include "apply_moves.h"
#include "solve_yellow_corners_orient.h"

static int is_solved(char c[6][3][3]) {
    char colors[] = {'W','R','G','O','B','Y'};
    for (int f = 0; f < 6; f++)
        for (int r = 0; r < 3; r++)
            for (int k = 0; k < 3; k++)
                if (c[f][r][k] != colors[f]) return 0;
    return 1;
}

static int dfr_moves_needed(char c[6][3][3]) {
    if (c[5][0][2] == 'Y') return 0;   // Already oriented (Yellow at the bottom)
    if (c[1][2][0] == 'Y') return 2;   // If Yellow is on the right, 2 repetitions of (R U R' U') are sufficient
    if (c[2][2][2] == 'Y') return 4;   // If the yellow one is at the front, you need to do 4 times (R U R' U')
    return -1;
}

void solve_yellow_corners_orient(char cube[6][3][3]) {
    printf("\n=== STEP 7: YELLOW CORNERS ORIENT ===\n");

    if (is_solved(cube)) {
        printf("  Already solved!\n");
        printf("\n=== CUBE SOLVED! ===\n\n");
        return;
    }

    // The correct algorithm to use to rotate the corner on the bottom (D) layer whilst keeping it in place
    const char* rot = "R U R' U'";

    for (int corner = 0; corner < 4; corner++) {
        int needed = dfr_moves_needed(cube);

        if (needed == -1) {
            printf("  ERR: Corner %d No yellow DFR!\n", corner);
            return;
        }

        printf("  Corner %d: %d moves\n", corner, needed);

        // R U R' U' x – apply as required
        for (int i = 0; i < needed; i++) {
            apply_moves(cube, rot);
        }

        /*
         * CRITICAL POINT: Whilst the R U R' U' algorithm rotates the DFR corner
         * in situ, it temporarily disrupts the top (U) layer. However, as the
         * total number of moves will be a multiple of 6 once all corners are
         * finished, the top layer magically reverts to its original (solved)
         * state.
         *
         * Therefore, we do not need to perform any 'compensation' (D'). We
         * simply perform a single D move to bring the next disrupted corner to
         * the DFR position.
         */
        if (corner < 3) {
            apply_moves(cube, "D");
            printf("  Next corner: D\n");
        }
    }

    // Final alignment: Rotate layer D until the corners are in place
    printf("  Final alignment...\n");
    for (int d = 0; d < 4; d++) {
        if (is_solved(cube)) break;
        apply_moves(cube, "D");
    }

    if (is_solved(cube))
        printf("\n=== CUBE SOLVED! ===\n\n");
    else
        printf("\n=== ORIENT FAILED ===\n\n");
}