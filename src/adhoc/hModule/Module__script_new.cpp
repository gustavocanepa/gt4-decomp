#include "types.h"
extern "C" char HSymbol__nil_00306FB8[];

extern "C" void HModule__dynamicAssign(s32 *buf, void *src);
extern "C" void RefCounter__retain(s32 obj);
extern "C" void RefCounter__release(s32 obj);
extern "C" void hModuleHandle__destroy(s32 *buf, s32 flags);

extern "C" void Module__script_new(s32 *ret)
{
    s32 buf[4];

    HModule__dynamicAssign(buf, HSymbol__nil_00306FB8);
    if (ret != buf) {
        s32 obj = buf[0];
        if (obj != 0)
            RefCounter__retain(obj);
        s32 old = *ret;
        if (old != 0)
            RefCounter__release(old);
        *ret = obj;
    }
    hModuleHandle__destroy(buf, 2);
}
