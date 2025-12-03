#include "hw.h"
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/adc.h>

#define STEP_PIN GPIO5
#define DIR_PIN  GPIO4
#define STEP_PORT GPIOA

#define POS_CHANNEL 3
#define ACC_CHANNEL 1

void hw_init(void){
    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_ADC1);

    // GPIO
    gpio_mode_setup(STEP_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, STEP_PIN | DIR_PIN);

    // ADC
    adc_power_off(ADC1);
    adc_calibrate(ADC1);
    adc_set_sample_time(ADC1, ACC_CHANNEL, ADC_SMPR_SMP_247DOT5CYC);
    adc_set_sample_time(ADC1, POS_CHANNEL, ADC_SMPR_SMP_247DOT5CYC);
    adc_power_on(ADC1);
}

uint16_t hw_read_adc(uint8_t channel){
    adc_set_regular_sequence(ADC1, 1, &channel);
    adc_start_conversion_regular(ADC1);
    while(!adc_eoc(ADC1));
    return adc_read_regular(ADC1);
}

void hw_step_high(void){ gpio_set(STEP_PORT, STEP_PIN); }
void hw_step_low(void){ gpio_clear(STEP_PORT, STEP_PIN); }
void hw_set_dir(uint8_t forward){
    if(forward) gpio_set(STEP_PORT, DIR_PIN);
    else gpio_clear(STEP_PORT, DIR_PIN);
}
