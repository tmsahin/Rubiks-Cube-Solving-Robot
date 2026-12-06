#include <stdio.h>
#include "moves.h"
#include "print.h"
#include "scramble.h"
#include "apply_moves.h"
#include "solve_white_cross.h"
#include "solve_white_corners.h"
#include "solve_second_layer.h"
#include "solve_yellow_cross.h"
#include "solve_yellow_edges.h"
#include "solve_yellow_corners_pos.h"
#include "solve_yellow_corners_orient.h"

int main() {
    // CUSTOM CUBE STATE
    // Faces: 0: U (White), 1: R (Red), 2: F (Green), 3: L (Orange), 4: B (Blue), 5: D (Yellow)
    char cube[6][3][3] = {
        { {'W','W','W'}, {'W','W','W'}, {'W','W','W'} }, // U (White)
        { {'R','R','R'}, {'R','R','R'}, {'R','R','R'} }, // R (Red)
        { {'G','G','G'}, {'G','G','G'}, {'G','G','G'} }, // F (Green)
        { {'O','O','O'}, {'O','O','O'}, {'O','O','O'} }, // L (Orange)
        { {'B','B','B'}, {'B','B','B'}, {'B','B','B'} }, // B (Blue)
        { {'Y','Y','Y'}, {'Y','Y','Y'}, {'Y','Y','Y'} } // D (Yellow)
    };


    printf("Initial Status:\n\n");
    print_cube(cube);
    printf("\n");

    scramble_cube(cube, 50);
    printf("After scrambling:\n\n");
    print_cube(cube);
    printf("\n");

    solve_white_cross(cube);
    printf("After white cross:\n");
    print_cube(cube);

    solve_white_corners(cube);
    printf("After white corners:\n");
    print_cube(cube);

    solve_second_layer(cube);
    printf("After second layer:\n");
    print_cube(cube);

    solve_yellow_cross(cube);
    printf("After yellow cross:\n");
    print_cube(cube);

    solve_yellow_edges(cube);
    printf("After yellow edges:\n");
    print_cube(cube);

    solve_yellow_corners_pos(cube);
    printf("After yellow corners position:\n");
    print_cube(cube);

    solve_yellow_corners_orient(cube);
    printf("Final state:\n");
    print_cube(cube);
    
    return 0;
}