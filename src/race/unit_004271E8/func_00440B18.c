#include "specdb_key.h"
#include "types.h"
void *memcpy(void *, const void *, unsigned int);

SpecDbKey func_00440B18(const char *arg0) {
    SpecDbKey var_v1;

    var_v1 = -1;
    if (arg0 != 0) {
        var_v1 = func_00447CF8(0x1E, arg0);
    }
    return var_v1;
}
