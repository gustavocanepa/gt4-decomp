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

union U {
    Str s;
    s32 h[4];
};

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *, void *);
};

struct VEntry2 {
    short delta;
    short index;
    s32 (*fn)(void *);
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

struct ObjPair {
    Obj *a;
    Obj *b;
};

extern char D_0068EE68[];

extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 func_00145AD8(void *arg0, const char *name);
extern "C" s32 gamedata__readWordAt0x14_00147D80(void *arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);
extern "C" s32 func_00441298(char *arg0, s32 arg1);
extern "C" struct S00659988 *typeInfo__Char(void);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

static inline const char *c_str(Str *t) {
    s32 len = *(s32 *)(t->p - 0x10);
    if (len == 0) return D_0068EE68;
    t->p[len] = 0;
    return t->p;
}

extern "C" void MCarGarage__script_init(void **arg0, void *arg1, s32 arg2, ObjPair *arg3) {
    if (arg2 > 0) {
        Handle h;
        U u;
        U *pu;
        s32 res;
        void *hp;

        mCarGarage__initHandleFromCast(&h, arg1);
        pu = &u;
        {
            Obj *o = arg3->a;
            VEntry *e;
            hp = h.p;
            e = (VEntry *)(o->vtbl + 0x18);
            e->fn(pu, (char *)o + e->delta);
        }
        res = func_00145AD8(hp, c_str(&pu->s));
        str_release(&pu->s);
        if (res != 0 && arg2 >= 2) {
            s32 k = gamedata__readWordAt0x14_00147D80(h.p);
            Obj *b = arg3->b;
            VEntry2 *e2 = (VEntry2 *)(b->vtbl + 0x58);
            s32 v = e2->fn((char *)b + e2->delta);
            func_00441298((char *)k, v);
        }
        adhoc__boxInt(pu, res != 0);
        if ((void *)arg0 != (void *)pu) {
            void *p = pu->s.p;
            if (p != 0) {
                RefCounter__retain(p);
            }
            if (*arg0 != 0) {
                RefCounter__release(*arg0);
            }
            *arg0 = p;
        }
        HInt__dtor(pu, 2);
        mCarGarageHandle__destroy(&h, 2);
    }
}
