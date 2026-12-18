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

struct Handle {
    void *p;
    char pad[0xC];
};

extern Rep D_00659FA8;

extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_00146448(void *arg0, const char *arg1, char *arg2);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" Str *adhoc__add0x10ToInput_00314920(void *arg0);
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

extern "C" void MCarGarage__getCurrentPWR(void **arg0, void *arg1, s32 arg2, void *arg3) {
    if (arg2 > 0) {
        Handle h0;
        Handle o;
        char buf[0x80];
        Handle h;
        Str s;
        Handle *po;

        hString__initHandleFromCast(&h0, arg3);
        po = &o;
        mCarGarage__initHandleFromCast(po, arg1);
        {
            void *op = po->p;
            Str *t = adhoc__add0x10ToInput_00314920(h0.p);
            const char *c;
            s32 len = *(s32 *)(t->p - 0x10);
            if (len == 0) {
                c = "";
            } else {
                t->p[len] = 0;
                c = t->p;
            }
            func_00146448(op, c, buf);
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
        mCarGarageHandle__destroy(po, 2);
        hStringHandle__destroy(&h0, 2);
    }
}
