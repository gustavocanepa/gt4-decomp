#include "gt4/mFrameImageFace.h"
typedef int s32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; };
struct S00659988 { const char *name; };

extern void *mFrameImageFace__vtable;
extern "C" void RefHandle__destroy_00210710(void *, s32);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mImageFace__dtor(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}


extern "C" void mFrameImageFace__dtor(void *self, s32 deleteFlags) {
    ((struct mFrameImageFace *)self)->unk4 = &mFrameImageFace__vtable;
    RefHandle__destroy_00210710((char *)self + 0x12c, 0x2);
    RefHandle__destroy_00210710((char *)self + 0x128, 0x2);
    RefHandle__destroy_00210710((char *)self + 0x124, 0x2);
    RefHandle__destroy_00210710((char *)self + 0x120, 0x2);
    RefHandle__destroy_00210710((char *)self + 0x11c, 0x2);
    RefHandle__destroy_00210710((char *)self + 0x118, 0x2);
    RefHandle__destroy_00210710((char *)self + 0x114, 0x2);
    RefHandle__destroy_00210710((char *)self + 0x110, 0x2);
    str_release((Str *)((char *)self + 0x10c));
    str_release((Str *)((char *)self + 0x108));
    str_release((Str *)((char *)self + 0x104));
    str_release((Str *)((char *)self + 0x100));
    str_release((Str *)((char *)self + 0xfc));
    str_release((Str *)((char *)self + 0xf8));
    str_release((Str *)((char *)self + 0xf4));
    str_release((Str *)((char *)self + 0xf0));
    mImageFace__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x138, 0x4, "RefCounter");
    }
}
