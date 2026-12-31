#include "specdb_key.h"
#include "types.h"

extern "C" const char *func_00447E18(const char *);

extern "C" s32 SPEC_DATABASE__GetCarNameInfo(long, void *);

extern "C" s32 func_004480D8(void *key, void *out) {
    const char *p = func_00447E18((const char *)key);
    if (p == 0)
        return 0;
    return SPEC_DATABASE__GetCarNameInfo(func_00447BB8(p), out);
}
