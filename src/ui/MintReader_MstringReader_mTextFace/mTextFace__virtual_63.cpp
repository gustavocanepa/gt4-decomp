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

extern "C" void mSceneViewFace__noOp(void);
extern "C" void func_002B71D0(void *, s32);
extern "C" void func_00245270(void *, void *);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" s32 ui__add0x8ToInput(s32);
extern "C" void func_002450E8(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)s->p - 1;
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

struct mTextFaceInternal {
    char pad0[0x104];
    s32 unk104;
};

extern "C" void mTextFace__virtual_63(mTextFaceInternal *arg0) {
    Str s0;
    s32 *v_s3 = &arg0->unk104;
    mSceneViewFace__noOp();
    func_002B71D0(&s0, *v_s3);
    func_00245270(arg0, &s0);
    str_release(&s0);
    func_002450E8(arg0, ui__add0x8ToInput(*v_s3));
}
