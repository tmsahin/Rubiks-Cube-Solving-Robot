cmake_minimum_required(VERSION 3.10)

project(RubiksCubeSimulation C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Cube model + layer-by-layer solver (no hardware dependencies).
add_library(cube_solver STATIC
        src/moves.c
        src/print.c
        src/scramble.c
        src/apply_moves.c
        src/solve_white_cross.c
        src/solve_white_corners.c
        src/solve_second_layer.c
        src/solve_yellow_cross.c
        src/solve_yellow_edges.c
        src/solve_yellow_corners_pos.c
        src/solve_yellow_corners_orient.c
)
target_include_directories(cube_solver PUBLIC include)

# Demo: scramble a virtual cube, then solve it step by step with printed output.
add_executable(rubiks_sim src/main.c)
target_link_libraries(rubiks_sim cube_solver)

# Automated tests (run with: ctest --output-on-failure).
enable_testing()
add_executable(test_solver tests/test_solver.c)
target_link_libraries(test_solver cube_solver)
add_test(NAME solver COMMAND test_solver)
