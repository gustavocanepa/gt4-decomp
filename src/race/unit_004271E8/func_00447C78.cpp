#include "types.h"

extern "C" char D_006235A8[];
extern "C" s32 database__resolveTypedId(void *arg0, s32 arg1, s32 arg2);

extern "C" s32 func_00447C78(s32 arg0) {
    return database__resolveTypedId(D_006235A8, arg0, 0x22);
}
