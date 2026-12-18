#include "types.h"

struct Global;
extern Global D_006235A8;

extern "C" s64 database__resolveTypedId(Global *g, const char *key, s32 kind);
extern "C" s32 func_004470E8(void *out, s64 id);

extern "C" s32 func_00447188(void *out, const char *key) {
    s64 id = database__resolveTypedId(&D_006235A8, key, 0x23);
    if (id == -1) {
        return 0;
    }
    return func_004470E8(out, id);
}
