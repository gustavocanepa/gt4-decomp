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

struct Info {
    char pad[0x94];
    void *f94;
    void *f98;
    void *f9C;
    void *fA0;
};

extern Rep D_00659FA8;
extern char D_00645570[];

extern "C" s32 func_001F1368(void *);
extern "C" void mUpdateContext__Sync(int);
extern "C" void hArrayHandle__initRetained(void *, void *);
extern "C" void hArrayHandle__copyRetained(void *, void *);
extern "C" void hArrayHandle__destroy(void *, int);
extern "C" void *func_002EEEB0(void *, void *, void *);
extern "C" void *hArray__allocateHandle_002EFBF0(void *);
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, void *);
extern "C" void RefHandle__destroy_00309378(void *, int);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" s32 func_004FE8D0(void *);
extern "C" Info *network__readWordAt0x5A8Plus0x1D8_004FEC48(void *);
extern "C" s32 func_0057F260(Info *);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *);
extern "C" void *func_005C2630(void *, s32, s32, Info *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void *func_001F7860(void *arg0, void *arg1) {
    Str sp0;
    char sp10[0x10];
    Str sp20;
    Str sp30;
    Str sp40;
    Str sp50;
    Str sp60;
    Str sp70;
    s32 sp80;
    while (func_004FE8D0(D_00645570) == 0) {
        mUpdateContext__Sync(1);
    }
    if (func_001F1368(arg1) == 0) {
        sp80 = 0;
        hArrayHandle__initRetained(arg0, &sp80);
        return arg0;
    }
    Info *info = network__readWordAt0x5A8Plus0x1D8_004FEC48(D_00645570);
    hArray__allocateHandle_002EFBF0(&sp0);
    Str *p10 = (Str *)sp10;
    Str *p30 = &sp30;
    void *obj = sp0.p;
    {
        Rep *rp = &D_00659FA8;
        char *d;
        if (rp->sel != 0) {
            d = func_005C2560(rp);
        } else {
            d = (char *)(rp + 1);
            rp->ref++;
        }
        p30->p = d;
        func_005C2630(p30, 0, -1, info, func_0057F260(info));
        hString__allocateHandle(&sp20, p30);
        func_002EEEB0(p10, obj, &sp20);
        RefHandle__destroy_00309378(p10, 2);
        hStringHandle__destroy(&sp20, 2);
        str_release(p30);
    }
    {
        Str *q = &sp40;
        void *o = sp0.p;
        adhoc__boxInt(q, info->f94);
        func_002EEEB0(p10, o, q);
        RefHandle__destroy_00309378(p10, 2);
        HInt__dtor(q, 2);
    }
    {
        Str *q = &sp50;
        void *o = sp0.p;
        adhoc__boxInt(q, info->f98);
        func_002EEEB0(p10, o, q);
        RefHandle__destroy_00309378(p10, 2);
        HInt__dtor(q, 2);
    }
    {
        Str *q = &sp60;
        void *o = sp0.p;
        adhoc__boxInt(q, info->f9C);
        func_002EEEB0(p10, o, q);
        RefHandle__destroy_00309378(p10, 2);
        HInt__dtor(q, 2);
    }
    {
        Str *q = &sp70;
        void *o = sp0.p;
        adhoc__boxInt(q, info->fA0);
        func_002EEEB0(p10, o, q);
        RefHandle__destroy_00309378(p10, 2);
        HInt__dtor(q, 2);
    }
    hArrayHandle__copyRetained(arg0, &sp0);
    hArrayHandle__destroy(&sp0, 2);
    return arg0;
}
