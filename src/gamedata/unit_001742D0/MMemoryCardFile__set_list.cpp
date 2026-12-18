#include "types.h"

extern "C" void *mMemoryCardFile__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mMemoryCardFileHandle__destroy(void *arg0, int arg1);
extern "C" void mMemoryCardPlayList__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mMemoryCardPlayListHandle__destroy(void *arg0, int arg1);
extern "C" int __dynamic_cast_2(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

extern char D_005D1E70[];
extern char D_005D1260[];

extern "C" void MMemoryCardFile__set_list(void *unused0, void *arg1, s32 arg2, void *arg3) {
    s32 buf[4];
    char *s0;
    char *v1;
    char *v0;

    mMemoryCardFile__initHandleFromCast(buf, arg1);
    v1 = *(char **)((char *)buf[0] + 0x10);
    s0 = 0;
    if (v1 != 0) {
        v0 = *(char **)(v1 + 0x4C);
        s0 = (char *)__dynamic_cast_2(*(s32 *)(v0 + 4), (s32)D_005D1E70, 0,
                                   (s32)(v1 + *(s16 *)v0), (s32)D_005D1260, (s32)v1);
    }
    mMemoryCardFileHandle__destroy(buf, 2);
    if (s0 != 0 && arg2 > 0) {
        mMemoryCardPlayList__initHandleFromCast(buf, arg3);
        *(s32 *)(s0 + 0x50) = *(s32 *)((char *)buf[0] + 0x10);
        mMemoryCardPlayListHandle__destroy(buf, 2);
    }
}
