#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct S00659988 {
    const char *name;
};

struct Str {
    char *p;
    char pad[0xC];
};

extern Rep D_00659FA8;
extern char D_006923E8[];

extern "C" void mPhotoRenderFace__initHandleFromCast(s32 *arg0, void *arg1);
extern "C" const char *gamedata__forwardWordAt0xA0(s32 arg0);
extern "C" void mPhotoRenderFaceHandle__destroy(s32 *arg0, int arg1);
extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MPhotoRenderFace__getPrinterName(s32 *arg0, void *arg1) {
    s32 buf[4];
    s32 spare[4];
    Str s;
    Str *ps;
    const char *src;
    s32 newVal;
    s32 oldVal;

    mPhotoRenderFace__initHandleFromCast(buf, arg1);
    src = gamedata__forwardWordAt0xA0(buf[0]);
    mPhotoRenderFaceHandle__destroy(buf, 2);
    ps = &s;
    if (src == 0) {
        src = D_006923E8;
    }
    {
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        ps->p = d;
    }
    func_005C2630(ps, 0, -1, src, func_0057F260(src));
    hString__allocateHandle(buf, ps);
    if (arg0 != buf) {
        newVal = buf[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    hStringHandle__destroy(buf, 2);
    str_release(ps);
}
