#include "specdb_key.h"
typedef int s32;

extern "C" s32 func_00448368(SpecDbKey a);

extern "C" s32 func_00448398(const char *name) {
    return func_00448368(func_00447C78(name));
}
