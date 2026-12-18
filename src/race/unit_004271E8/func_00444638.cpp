#include "types.h"

struct Global;
extern Global D_006235A8;

extern "C" s64 database__resolveTypedId(Global *g, const char *key, s32 kind);
extern "C" s32 func_00444690(void *out, s64 id);

extern "C" s32 func_00444638(void *out, const char *key) {
    s64 id = database__resolveTypedId(&D_006235A8, key, 0x26);
    if (id == -1) {
        return 0;
    }
    return func_00444690(out, id);
}
