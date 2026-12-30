#include "specdb_key.h"
#include "types.h"
void *memcpy(void *, const void *, unsigned int);

SpecDbKey func_004409D8(const char *arg0) {
    SpecDbKey var_v1;

    var_v1 = -1;
    if (arg0 != 0) {
        var_v1 = func_00447CF8(0x1D, arg0);
    }
    return var_v1;
}
