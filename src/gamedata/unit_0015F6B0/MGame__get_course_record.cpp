#include "types.h"

struct Obj { char pad[0x10]; char *p10; };

extern "C" s32 *mGame__initHandleFromCast(s32 *arg0);
extern "C" void func_0015D010(s32 *arg0, void *arg1);
extern "C" void mCourseRecordHandle__destroy(s32 *arg0, int arg1);
extern "C" void mGameHandle__destroy(s32 *arg0, int arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MGame__get_course_record(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1;
    s32 newVal;
    s32 oldVal;

    mGame__initHandleFromCast(buf0);
    p1 = buf1;
    func_0015D010(p1, ((Obj *)buf0[0])->p10 + 0x14A30);
    if (arg0 != p1) {
        newVal = *p1;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    mCourseRecordHandle__destroy(p1, 2);
    mGameHandle__destroy(buf0, 2);
}
