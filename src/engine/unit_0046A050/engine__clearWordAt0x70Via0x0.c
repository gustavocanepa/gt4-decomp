#include "types.h"
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

void engine__clearWordAt0x70Via0x0(void **arg0) {
    M2C_FIELD(*arg0, s32 *, 0x70) = 0;
}
