/*
 * Automated tests for the cube model and the layer-by-layer solver.
 *
 * The solver prints a lot while it works, so stdout is silenced and all test
 * reporting goes to stderr. The process exit code is 0 only if every check
 * passes (this is what CTest looks at).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "apply_moves.h"
#include "moves.h"
#include "scramble.h"
#include "solve_second_layer.h"
#include "solve_white_corners.h"
#include "solve_white_cross.h"
#include "solve_yellow_corners_orient.h"
#include "solve_yellow_corners_pos.h"
#include "solve_yellow_cross.h"
#include "solve_yellow_edges.h"

#ifdef _WIN32
#define NULL_DEVICE "NUL"
#else
#define NULL_DEVICE "/dev/null"
#endif

/* Face order used everywhere: U, R, F, L, B, D. */
static const char FACE_COLOUR[6] = {'W', 'R', 'G', 'O', 'B', 'Y'};
static const char *FACE_NAME[6] = {"U", "R", "F", "L", "B", "D"};

/* Number of random scrambles used by test_random_scrambles(). */
#define RANDOM_SCRAMBLES 5000

static int failures = 0;

#define CHECK(cond, ...)                                                     \
    do {                                                                     \
        if (!(cond)) {                                                       \
            failures++;                                                      \
            fprintf(stderr, "  FAIL: ");                                     \
            fprintf(stderr, __VA_ARGS__);                                    \
            fprintf(stderr, "\n");                                           \
        }                                                                    \
    } while (0)

static void init_solved(char c[6][3][3]) {
    for (int f = 0; f < 6; f++)
        for (int r = 0; r < 3; r++)
            for (int k = 0; k < 3; k++)
                c[f][r][k] = FACE_COLOUR[f];
}

static int is_solved(char c[6][3][3]) {
    for (int f = 0; f < 6; f++)
        for (int r = 0; r < 3; r++)
            for (int k = 0; k < 3; k++)
                if (c[f][r][k] != FACE_COLOUR[f]) return 0;
    return 1;
}

/* Every colour must appear exactly 9 times and the centres must never move. */
static int is_valid_state(char c[6][3][3]) {
    int count[256] = {0};
    for (int f = 0; f < 6; f++) {
        if (c[f][1][1] != FACE_COLOUR[f]) return 0;
        for (int r = 0; r < 3; r++)
            for (int k = 0; k < 3; k++) count[(unsigned char)c[f][r][k]]++;
    }
    for (int i = 0; i < 6; i++)
        if (count[(unsigned char)FACE_COLOUR[i]] != 9) return 0;
    return 1;
}

static void solve_all_steps(char c[6][3][3]) {
    solve_white_cross(c);
    solve_white_corners(c);
    solve_second_layer(c);
    solve_yellow_cross(c);
    solve_yellow_edges(c);
    solve_yellow_corners_pos(c);
    solve_yellow_corners_orient(c);
}

/* Small deterministic PRNG so every run tests the same scrambles. */
static unsigned long long rng_state = 88172645463325252ULL;
static unsigned int next_random(void) {
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 7;
    rng_state ^= rng_state << 17;
    return (unsigned int)(rng_state >> 32);
}

static const char *ALL_MOVES[18] = {"U", "U'", "U2", "R", "R'", "R2",
                                    "F", "F'", "F2", "L", "L'", "L2",
                                    "B", "B'", "B2", "D", "D'", "D2"};

static void random_scramble(char *out, int length) {
    out[0] = '\0';
    for (int i = 0; i < length; i++) {
        if (i) strcat(out, " ");
        strcat(out, ALL_MOVES[next_random() % 18]);
    }
}

/* ---------------------------------------------------------------- tests */

static void test_move_identities(void) {
    fprintf(stderr, "[1] move identities\n");
    for (int f = 0; f < 6; f++) {
        const char *n = FACE_NAME[f];
        char seq[64], cube[6][3][3];

        snprintf(seq, sizeof seq, "%s %s %s %s", n, n, n, n);
        init_solved(cube); apply_moves(cube, seq);
        CHECK(is_solved(cube), "%s four times should return to solved", n);

        snprintf(seq, sizeof seq, "%s' %s' %s' %s'", n, n, n, n);
        init_solved(cube); apply_moves(cube, seq);
        CHECK(is_solved(cube), "%s' four times should return to solved", n);

        snprintf(seq, sizeof seq, "%s %s'", n, n);
        init_solved(cube); apply_moves(cube, seq);
        CHECK(is_solved(cube), "%s then %s' should return to solved", n, n);

        snprintf(seq, sizeof seq, "%s2 %s2", n, n);
        init_solved(cube); apply_moves(cube, seq);
        CHECK(is_solved(cube), "%s2 twice should return to solved", n);

        snprintf(seq, sizeof seq, "%s %s", n, n);
        char cube2[6][3][3];
        init_solved(cube);  apply_moves(cube, seq);
        init_solved(cube2); snprintf(seq, sizeof seq, "%s2", n); apply_moves(cube2, seq);
        CHECK(memcmp(cube, cube2, sizeof cube) == 0, "%s %s should equal %s2", n, n, n);
    }
    /* Known property: (R U R' U') has order 6. */
    char cube[6][3][3];
    init_solved(cube);
    for (int i = 0; i < 6; i++) apply_moves(cube, "R U R' U'");
    CHECK(is_solved(cube), "(R U R' U') repeated 6 times should return to solved");
    init_solved(cube);
    for (int i = 0; i < 5; i++) apply_moves(cube, "R U R' U'");
    CHECK(!is_solved(cube), "(R U R' U') repeated 5 times should NOT be solved");
}

static void test_scramble_and_undo(void) {
    fprintf(stderr, "[2] scramble then undo_scramble\n");
    for (int i = 0; i < 20; i++) {
        char cube[6][3][3];
        init_solved(cube);
        scramble_cube(cube, 30);
        CHECK(is_valid_state(cube), "scrambled cube must keep valid colour counts");
        undo_scramble(cube);
        CHECK(is_solved(cube), "undo_scramble should restore the solved cube (run %d)", i);
    }
}

static void test_single_moves_and_solved(void) {
    fprintf(stderr, "[3] solver on solved cube and on every single move\n");
    char cube[6][3][3];
    init_solved(cube);
    solve_all_steps(cube);
    CHECK(is_solved(cube), "solved cube should stay solved");
    for (int m = 0; m < 18; m++) {
        init_solved(cube);
        apply_moves(cube, ALL_MOVES[m]);
        solve_all_steps(cube);
        CHECK(is_solved(cube), "solver failed after single move %s", ALL_MOVES[m]);
    }
}

static void test_random_scrambles(void) {
    fprintf(stderr, "[4] solver on %d random scrambles (length 5-50)\n", RANDOM_SCRAMBLES);
    unsigned long min_moves = (unsigned long)-1, max_moves = 0, total_moves = 0;
    int solved = 0, invalid = 0;
    char scramble[512];

    for (int i = 0; i < RANDOM_SCRAMBLES; i++) {
        char cube[6][3][3];
        init_solved(cube);
        random_scramble(scramble, 5 + (int)(next_random() % 46));
        apply_moves(cube, scramble);
        if (!is_valid_state(cube)) { invalid++; continue; }

        g_move_count = 0;
        solve_all_steps(cube);
        unsigned long used = g_move_count;

        if (is_solved(cube)) {
            solved++;
            total_moves += used;
            if (used < min_moves) min_moves = used;
            if (used > max_moves) max_moves = used;
        } else {
            failures++;
            if (failures <= 5) fprintf(stderr, "  FAIL: not solved after scramble: %s\n", scramble);
        }
    }
    CHECK(invalid == 0, "%d scrambles produced an invalid cube state", invalid);
    fprintf(stderr, "  solved %d / %d\n", solved, RANDOM_SCRAMBLES);
    if (solved) {
        fprintf(stderr, "  solution length (moves): min %lu, average %.1f, max %lu\n",
                min_moves, (double)total_moves / solved, max_moves);
    }
}

int main(void) {
    if (!freopen(NULL_DEVICE, "w", stdout)) {
        fprintf(stderr, "could not silence stdout\n");
        return 2;
    }
    test_move_identities();
    test_scramble_and_undo();
    test_single_moves_and_solved();
    test_random_scrambles();

    if (failures) {
        fprintf(stderr, "\n%d check(s) FAILED\n", failures);
        return 1;
    }
    fprintf(stderr, "\nAll checks passed\n");
    return 0;
}
