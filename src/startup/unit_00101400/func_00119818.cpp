#include "types.h"

extern "C" char *D_00622F4C;
extern "C" void *race__passWordAt0x490AsSecondArg_00441248(void *arg0);
extern "C" void race__adjustArg0By0x180(void *arg0, void *arg1);

extern "C" void func_00119818(void *arg0) {
    char *p = D_00622F4C + 0x13938;
    s32 same = *(long long *)race__passWordAt0x490AsSecondArg_00441248(p) == -1;
    if (!same) {
        race__adjustArg0By0x180(arg0, race__passWordAt0x490AsSecondArg_00441248(p));
    }
}
