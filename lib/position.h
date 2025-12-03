#ifndef POSITION_H
#define POSITION_H
#include <stdint.h>

extern long currentPosition;
extern long targetPosition;

void pos_update(long target);
long pos_get(void);

#endif
