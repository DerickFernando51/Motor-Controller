#include "stepper.h"

int main(void){
    stepper_init();
    while(1){
        stepper_loop();
    }
}
