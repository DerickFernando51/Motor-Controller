#ifndef HW_H
#define HW_H
#include <stdint.h>

// Stepper pins
#define STEP_PIN    5       // PA5
#define DIR_PIN     4       // PA4
#define STEP_PORT   GPIOA

// ADC channels
#define POS_CHANNEL 3       // PA3
#define ACC_CHANNEL 1       // PA1

// Function prototypes
void hw_init(void);
void hw_step_high(void);
void hw_step_low(void);
void hw_set_dir(uint8_t dir);
uint16_t hw_read_adc(uint8_t channel);
void delay_us(volatile uint32_t us);

#endif
