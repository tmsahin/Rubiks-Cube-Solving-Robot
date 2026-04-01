cmake_minimum_required(VERSION 3.10)

# Proje adı ve dili
project(RubiksCubeSolver C)

# C standardı
set(CMAKE_C_STANDARD 99)

# Kaynak dosyalar
set(SOURCES
        main.c
        moves.c
        print.c
        scramble.c
        apply_moves.c
        solve_white_cross.c
        solve_white_cross.h
        solve_white_corners.c
        solve_white_corners.h
        solve_second_layer.c
        solve_second_layer.h
        solve_yellow_cross.c
        solve_yellow_cross.h
        solve_yellow_edges.c
        solve_yellow_edges.h
        solve_yellow_corners_pos.c
        solve_yellow_corners_pos.h
        solve_yellow_corners_orient.c
        solve_yellow_corners_orient.h
)

# Çıktı dosyası
add_executable(RubiksCubeSolver ${SOURCES})

add_executable(rubik main.c moves.c print.c scramble.c apply_moves.c)