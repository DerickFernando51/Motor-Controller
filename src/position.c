#include "position.h"

long currentPosition = 0;
long targetPosition = 0;

void pos_update(long target){ targetPosition = target; }
long pos_get(void){ return currentPosition; }
