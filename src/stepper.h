#ifndef STEPPER_H
#define STEPPER_H
#include <stdint.h>

void stepper_init(void);
void stepper_forward(uint16_t delay_us);
void stepper_backward(uint16_t delay_us);
void stepper_loop(void);

#endif
