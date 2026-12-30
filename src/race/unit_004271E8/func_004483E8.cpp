#include "specdb_key.h"
typedef int s32;

extern "C" s32 func_004483B8(SpecDbKey a);

extern "C" s32 func_004483E8(const char *name) {
    return func_004483B8(func_00447C50(name));
}
