#ifndef APPLY_MOVES_H
#define APPLY_MOVES_H

/* Total number of moves applied so far (simulation only). */
extern unsigned long g_move_count;

void apply_move(char cube[6][3][3], const char* move);
void apply_moves(char cube[6][3][3], const char* sequence);
void apply_moves_math(char cube[6][3][3], const char* sequence);

#endif