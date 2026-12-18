#include "types.h"

extern "C" void mCarFaceHandle__destroy(void *arg0, int arg1);
extern "C" void *mCarFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mCarModelHandle__initRetained(void *arg0, void *arg1);
extern "C" void mCarModelHandle__destroy(void *arg0, int arg1);
extern "C" void *mCarModel__initHandleFromCast(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

extern "C" void MCarFace__set_car_model(void *arg0, void *arg1, s32 arg2, s32 *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 newVal;
    s32 oldVal;

    if (arg2 > 0) {
        mCarFace__initHandleFromCast(buf0, arg1);
        if (*arg3 == 0) {
            s32 *p = buf1;
            s32 *pf = (s32 *)((char *)buf0[0] + 0x2A4);
            buf2[0] = 0;
            mCarModelHandle__initRetained(p, buf2);
            if (pf != p) {
                newVal = *p;
                if (newVal != 0) {
                    RefCounter__retain(newVal);
                }
                oldVal = *pf;
                if (oldVal != 0) {
                    RefCounter__release(oldVal);
                }
                *pf = newVal;
            }
            mCarModelHandle__destroy(p, 2);
        } else {
            s32 *p = buf1;
            mCarModel__initHandleFromCast(p, arg3);
            s32 *pf = (s32 *)((char *)buf0[0] + 0x2A4);
            if (pf != p) {
                newVal = *p;
                if (newVal != 0) {
                    RefCounter__retain(newVal);
                }
                oldVal = *pf;
                if (oldVal != 0) {
                    RefCounter__release(oldVal);
                }
                *pf = newVal;
            }
            mCarModelHandle__destroy(p, 2);
        }
        mCarFaceHandle__destroy(buf0, 2);
    }
}
