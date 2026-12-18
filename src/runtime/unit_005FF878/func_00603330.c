#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s64 *race__passWordAt0x490AsSecondArg_00441248();                               /* extern */

s32 func_00603330(void) {
    return ~*race__passWordAt0x490AsSecondArg_00441248() == 0;
}
