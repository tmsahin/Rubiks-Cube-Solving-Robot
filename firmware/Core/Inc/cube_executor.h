#ifndef CUBE_EXECUTOR_H
#define CUBE_EXECUTOR_H

#include "main.h"

// Define directions
#define DIR_CW 0
#define DIR_CCW 1

// Functions
void execute_motor_move(const char *move);
void rotate_motor(int motor_num, int direction, int steps);
void run_motor_test_sequence(void);

extern int solve_move_counter;
void reset_solve_move_counter(void);

#endif /* CUBE_EXECUTOR_H */
