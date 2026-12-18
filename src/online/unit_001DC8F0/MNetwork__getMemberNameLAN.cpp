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

struct Handle {
    void *p;
    char pad[0xC];
};

extern Rep D_00659FA8;

extern "C" void mNetworkHandle__destroy(void *arg0, int arg1);
extern "C" void mNetwork__initHandleFromCast(void *arg0, void *arg1);
extern "C" s64 online__returnZero_001F6A48(void *arg0, void *arg1, s32 arg2);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 adhoc__readWordAt0x10_002FE250(void *arg0);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);
extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MNetwork__getMemberNameLAN(void **arg0, void *arg1, s32 arg2, void *arg3) {
    if (arg2 > 0) {
        Handle h0;
        Handle o;
        char buf[0x80];
        Handle h;
        Str s;
        Handle *po;

        mNetwork__initHandleFromCast(&h0, arg1);
        po = &o;
        hInt__initHandleFromCast(po, arg3);
        {
            void *hp = h0.p;
            s32 n = adhoc__readWordAt0x10_002FE250(po->p);
            online__returnZero_001F6A48(hp, buf, n);
        }
        {
            Str *ps;
            Rep *r = &D_00659FA8;
            char *d;
            ps = &s;
            if (r->sel != 0) {
                d = func_005C2560(r);
            } else {
                d = (char *)(r + 1);
                r->ref++;
            }
            ps->p = d;
            func_005C2630(ps, 0, -1, buf, func_0057F260(buf));
            {
                Handle *ph = &h;
                hString__allocateHandle(ph, ps);
                if ((void *)arg0 != (void *)ph) {
                    void *p = ph->p;
                    if (p != 0) {
                        RefCounter__retain(p);
                    }
                    if (*arg0 != 0) {
                        RefCounter__release(*arg0);
                    }
                    *arg0 = p;
                }
                hStringHandle__destroy(ph, 2);
            }
            str_release(ps);
        }
        HInt__dtor(po, 2);
        mNetworkHandle__destroy(&h0, 2);
    }
}
