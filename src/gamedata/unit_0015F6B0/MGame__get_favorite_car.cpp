#include "types.h"

struct Obj { char pad[0x10]; char *p10; };

extern "C" s32 *mGame__initHandleFromCast(s32 *arg0);
extern "C" void func_001C0E78(s32 *arg0, void *arg1);
extern "C" void mFavoriteHandle__destroy(s32 *arg0, int arg1);
extern "C" void mGameHandle__destroy(s32 *arg0, int arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MGame__get_favorite_car(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;
    s32 newVal;
    s32 oldVal;

    mGame__initHandleFromCast(p1);
    func_001C0E78(buf0, ((Obj *)*p1)->p10 + 0x38960);
    if (arg0 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    mFavoriteHandle__destroy(buf0, 2);
    mGameHandle__destroy(p1, 2);
}
