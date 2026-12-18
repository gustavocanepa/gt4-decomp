#include "types.h"

struct Obj {
    char pad0[4];
    s32 unk4;
};

extern "C" s32 CourseData__getRunway(s32 arg0);

extern "C" s32 runtime__forwardWordAt0x4ToCourseData_getRunway(Obj *arg0)
{
    return CourseData__getRunway(arg0->unk4);
}
