#include "stepper.h"
#include "hw.h"
#include "position.h"
#include "accel.h"
#include <stdint.h>

// crude delay
void delay_us(volatile uint32_t us){
    for(uint32_t i=0;i<us*10;i++);
}

void stepper_init(void){ hw_init(); }

void stepper_forward(uint16_t step_delay_us){
    hw_step_high();
    delay_us(step_delay_us);
    hw_step_low();
    delay_us(step_delay_us);
    currentPosition++;
}

void stepper_backward(uint16_t step_delay_us){
    hw_step_high();
    delay_us(step_delay_us);
    hw_step_low();
    delay_us(step_delay_us);
    currentPosition--;
}

void stepper_loop(void){
    uint16_t posVal = hw_read_adc(POS_CHANNEL);
    pos_update(posVal * MAX_STEP / 4095);

    uint16_t accRaw = hw_read_adc(ACC_CHANNEL);
    uint8_t accVal = accRaw * 10 / 4095;

    uint16_t stepDelay = accel_to_delay(accVal);

    if(targetPosition > currentPosition){
        hw_set_dir(1);
        stepper_forward(stepDelay);
    } else if(targetPosition < currentPosition){
        hw_set_dir(0);
        stepper_backward(stepDelay);
    }
}
