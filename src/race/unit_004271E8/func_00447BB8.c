#include "specdb_key.h"
#include "types.h"
void *memcpy(void *, const void *, unsigned int);

SpecDbKey func_00447BB8(const char *arg0) {
    SpecDbKey var_v1;

    var_v1 = func_00447C00(arg0);
    if (var_v1 == -1) {
        var_v1 = func_00447C28(arg0);
    }
    return var_v1;
}
