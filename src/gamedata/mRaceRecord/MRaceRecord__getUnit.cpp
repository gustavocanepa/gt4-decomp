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
    char pad[0x1C];
};

struct VEntry {
    short delta;
    short index;
    void (*fn)(Str *, void *);
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

extern char D_00692A98[];

extern "C" void mRaceRecordUnitHandle__destroy(void *arg0, int arg1) throw();
extern "C" void func_001A4AA0(void *arg0, void *arg1) throw();
extern "C" void mRaceRecordHandle__destroy(void *arg0, int arg1) throw();
extern "C" void mRaceRecord__initHandleFromCast(void *arg0, void *arg1) throw();
extern "C" s32 gamedata__forwardWordAt0x10_001A6E28(void *arg0, const char *name) throw();
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name) throw();
extern "C" void RefCounter__retain(void *p) throw();
extern "C" void RefCounter__release(void *p) throw();
extern "C" struct S00659988 *typeInfo__Char(void) throw();

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

static inline const char *c_str(Str *t) {
    s32 len = *(s32 *)(t->p - 0x10);
    if (len == 0) return D_00692A98;
    t->p[len] = 0;
    return t->p;
}

extern "C" void MRaceRecord__getUnit(void **arg0, void *arg1, s32 arg2, void **arg3) {
    if (arg2 > 0) {
        Handle h;
        Str s;
        Str *ps;
        int res;

        mRaceRecord__initHandleFromCast(&h, arg1);
        {
            Obj *o = *(Obj **)arg3;
            void *hp;
            VEntry *e;
            ps = &s;
            hp = h.p;
            e = (VEntry *)(o->vtbl + 0x18);
            e->fn(ps, (char *)o + e->delta);
            res = gamedata__forwardWordAt0x10_001A6E28(hp, c_str(ps));
        }
        str_release(ps);
        mRaceRecordHandle__destroy(&h, 2);
        if (res != 0) {
            func_001A4AA0(&h, (void *)res);
            if ((void *)arg0 != (void *)&h) {
                void *p = h.p;
                if (p != 0) {
                    RefCounter__retain(p);
                }
                if (*arg0 != 0) {
                    RefCounter__release(*arg0);
                }
                *arg0 = p;
            }
            mRaceRecordUnitHandle__destroy(&h, 2);
        }
    }
}
