#include "cube_executor.h"
#include "main.h"
#include <string.h>

extern void delay_us(uint16_t us);

#define STEP_COUNT_90 400U // Steps for a 90-degree turn
#define STEP_DELAY_US 49U // Delay between step pulses
#define MOTOR_WAIT_MS 69U  // Wait time between turns

typedef struct {
  GPIO_TypeDef *dir_port;
  uint16_t dir_pin;
  GPIO_TypeDef *step_port;
  uint16_t step_pin;
} MotorPins;

static const MotorPins motors[6] = {
    {GPIOB, GPIO_PIN_15, GPIOA, GPIO_PIN_8}, // Motor 1 (U)
    {GPIOA, GPIO_PIN_15, GPIOI, GPIO_PIN_2}, // Motor 2 (R)
    {GPIOI, GPIO_PIN_3, GPIOH, GPIO_PIN_6},  // Motor 3 (F)
    {GPIOI, GPIO_PIN_0, GPIOG, GPIO_PIN_7},  // Motor 4 (L)
    {GPIOB, GPIO_PIN_4, GPIOG, GPIO_PIN_6},  // Motor 5 (B)
    {GPIOC, GPIO_PIN_6, GPIOC, GPIO_PIN_7}   // Motor 6 (D)
};

// Map face characters to motor indices
// U -> 0, R -> 1, F -> 2, L -> 3, B -> 4, D -> 5
static int face_to_motor_idx(char face) {
  switch (face) {
  case 'U':
    return 0;
  case 'R':
    return 1;
  case 'F':
    return 2;
  case 'L':
    return 3;
  case 'B':
    return 4;
  case 'D':
    return 5;
  default:
    return -1;
  }
}

void rotate_motor(int motor_num, int direction, int steps) {
  if (motor_num < 0 || motor_num >= 6)
    return;

  const MotorPins *motor = &motors[motor_num];

  // Set direction: RESET is CW (0), SET is CCW (1)
  if (direction == DIR_CW) {
    HAL_GPIO_WritePin(motor->dir_port, motor->dir_pin, GPIO_PIN_RESET);
  } else {
    HAL_GPIO_WritePin(motor->dir_port, motor->dir_pin, GPIO_PIN_SET);
  }

  // Pulse step pin
  for (int i = 0; i < steps; i++) {
    HAL_GPIO_WritePin(motor->step_port, motor->step_pin, GPIO_PIN_SET);
    delay_us(STEP_DELAY_US);
    HAL_GPIO_WritePin(motor->step_port, motor->step_pin, GPIO_PIN_RESET);
    delay_us(STEP_DELAY_US);
  }

  HAL_Delay(MOTOR_WAIT_MS);
}

int solve_move_counter = 0;

void reset_solve_move_counter(void) {
  solve_move_counter = 0;
}

void execute_motor_move(const char *move) {
  if (move == NULL || strlen(move) == 0)
    return;

  solve_move_counter++;

  char face = move[0];
  int motor_num = face_to_motor_idx(face);
  if (motor_num == -1)
    return;

  int direction = DIR_CW;
  int steps = STEP_COUNT_90;

  if (move[1] == '\'') {
    direction = DIR_CCW;
  } else if (move[1] == '2') {
    steps = STEP_COUNT_90 * 2;
  }

  rotate_motor(motor_num, direction, steps);
}

// Verification function: runs each motor sequentially 90 degrees CW and then
// CCW
void run_motor_test_sequence(void) {
  for (int i = 0; i < 6; i++) {
    // Rotate 90 degrees CW
    rotate_motor(i, DIR_CW, STEP_COUNT_90);
    HAL_Delay(500);
    // Rotate 90 degrees CCW
    rotate_motor(i, DIR_CCW, STEP_COUNT_90);
    HAL_Delay(500);
  }
}
