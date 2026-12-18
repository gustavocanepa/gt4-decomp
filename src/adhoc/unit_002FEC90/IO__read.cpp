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
    s32 p;
    char pad[0xC];
};

struct VEntry {
    s16 delta;
    s16 index;
    s32 (*fn)(void *, void *, s32);
};

/* Layout backed by config/class_layout.json, include/gt4/*.h, and bastring.h:
 *   VObj: stream vtable slot 50 (0x190 / 8) is read(void *buf, s32 count)
 *   Rep: GCC 2.96 basic_string header at p - sizeof(Rep)
 */
struct VObj {
    char pad[4];
    VEntry *vtbl;
};

extern Rep D_00659FA8;

extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32 arg0);
extern "C" void hIOHandle__destroy(void *arg0, int arg1) throw();
extern "C" void hIO__initHandleFromCast(void *arg0) throw();
extern "C" void RefHandle__destroy_00309378(void *arg0, s32 arg1);
extern "C" void RefHandle__initEmpty_0030BB18(void *a0);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C15B0(s32 n);
extern "C" void func_005C1648(void *p);
extern "C" char *func_005C2560(Rep *r);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);

extern "C" void IO__read(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    Handle o;
    if (arg2 == 1) {
        Handle buf1;
        Handle *pb;
        Str s;
        Handle h;
        s32 n;
        char *b;
        s32 len;
        Str *ps;
        hIO__initHandleFromCast(&o);
        pb = &buf1;
        hInt__initHandleFromCast(pb, arg3);
        n = adhoc__readWordAt0x10_002FE250(pb->p);
        b = func_005C15B0(n);
        {
            VObj *vo = (VObj *)o.p;
            VEntry *e = &vo->vtbl[50];
            len = e->fn((char *)vo + e->delta, b, n);
        }
        ps = &s;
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
        func_005C2630(ps, 0, -1, b, len);
        if (b != 0) {
            func_005C1648(b);
        }
        {
            Handle *ph = &h;
            hString__allocateHandle(ph, ps);
            if ((void *)arg0 != (void *)ph) {
                s32 newVal = ph->p;
                s32 oldVal;
                if (newVal != 0) {
                    RefCounter__retain(newVal);
                }
                oldVal = *arg0;
                if (oldVal != 0) {
                    RefCounter__release(oldVal);
                }
                *arg0 = newVal;
            }
            hStringHandle__destroy(ph, 2);
        }
        {
            Rep *q = (Rep *)ps->p - 1;
            if (--q->ref == 0) {
                s32 size = q->cap + 0x10;
                adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
            }
        }
        HInt__dtor(pb, 2);
        hIOHandle__destroy(&o, 2);
    } else {
        RefHandle__initEmpty_0030BB18(&o);
        if ((void *)arg0 != (void *)&o) {
            s32 newVal = o.p;
            s32 oldVal;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        RefHandle__destroy_00309378(&o, 2);
    }
}
