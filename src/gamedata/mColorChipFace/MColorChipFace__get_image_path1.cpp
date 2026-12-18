#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern "C" void mColorChipFace__initHandleFromCast(void *);
extern "C" void func_0015A1B8(void *, s32, s32);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mColorChipFaceHandle__destroy(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MColorChipFace__get_image_path1(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    Str s2;
    s32 buf3[4];
    s32 *p_s3;
    Str *p_s2;
    s32 newVal;
    s32 oldVal;
    p_s3 = buf3;
    p_s2 = &s2;
    mColorChipFace__initHandleFromCast(p_s3);
    func_0015A1B8(p_s2, *p_s3, 0x1);
    hString__allocateHandle(buf0, p_s2);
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
    hStringHandle__destroy(buf0, 0x2);
    str_release(p_s2);
    mColorChipFaceHandle__destroy(p_s3, 0x2);
}
