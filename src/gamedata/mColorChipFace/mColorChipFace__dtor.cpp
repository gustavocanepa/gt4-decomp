#include "gt4/mColorChipFace.h"
typedef int s32;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; };
struct S00659988 { const char *name; };

extern void *mColorChipFace__vtable;
extern "C" void RefHandle__destroy_00210710(void *, s32);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mWidget__dtor(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}


struct mColorChipFaceLayout {
    void *ref_count;          /* 0x00 */
    void *vtable;             /* 0x04: mColorChipFace vtable */
    char widget_body[0x98];   /* 0x08..0x9F: mWidget base fields */
    Str strings[2];           /* 0xA0, 0xA4: color/face string references */
    void *subobjects[2];      /* 0xA8, 0xAC */
    short flags;              /* 0xB0 */
};

extern "C" void mColorChipFace__dtor(mColorChipFaceLayout *self, s32 deleteFlags) {
    self->vtable = &mColorChipFace__vtable;
    if (self->subobjects != 0) {
        void **p0 = (void **)&self->flags;
        while (self->subobjects != p0) {
            p0--;
            RefHandle__destroy_00210710(p0, 0x2);
        }
    }
    if (self->strings != 0) {
        Str *p1 = (Str *)self->subobjects;
        while (self->strings != p1) {
            p1--;
            str_release(p1);
        }
    }
    mWidget__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xdc, 0x4, "RefCounter");
    }
}
