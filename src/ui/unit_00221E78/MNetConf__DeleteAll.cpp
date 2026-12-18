/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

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
    char pad[12];
};

struct VEntry {
    s16 delta;
    s16 index;
    void *fn;
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

struct Owner {
    char pad0[4];
    char *vtbl;
};

typedef void (*FnS)(Str *, void *);
typedef s32 (*FnR)(void *, Str *);

extern "C" void mNetConfHandle__destroy(void *, s32) throw();
extern "C" void mNetConf__initHandleFromCast(void *, s32) throw();
extern "C" void HInt__dtor(void *, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" struct S00659988 *typeInfo__Char(void);

extern "C" void MNetConf__DeleteAll(s32 *arg0, s32 arg1, s32 count, Obj **arg3) {
    s32 hv[4];
    s32 own[4];
    Str s;
    if (count > 0) {
        s32 *po = own;
        Str *ps;
        mNetConf__initHandleFromCast(po, arg1);
        {
            Owner *ow = (Owner *)po[0];
            Obj *o = *arg3;
            VEntry *e = (VEntry *)(o->vtbl + 0x18);
            VEntry *e2 = (VEntry *)(ow->vtbl + 0x310);
            void *this2 = (char *)ow + e2->delta;
            ps = &s;
            ((FnS)e->fn)(ps, (char *)o + e->delta);
            adhoc__boxInt(hv, ((FnR)e2->fn)(this2, ps));
        }
        if (arg0 != hv) {
            s32 v = hv[0];
            if (v != 0) {
                RefCounter__retain(v);
            }
            if (*arg0 != 0) {
                RefCounter__release(*arg0);
            }
            *arg0 = v;
        }
        HInt__dtor(hv, 2);
        {
            Rep *q = (Rep *)(ps->p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        mNetConfHandle__destroy(po, 2);
    }
}
