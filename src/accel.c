#include "accel.h"

uint16_t accel_to_delay(uint8_t accel){
    if(accel == 0) return 2000;   
    return 2000 / accel;           
}
