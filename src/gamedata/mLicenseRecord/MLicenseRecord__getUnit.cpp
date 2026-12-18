/* Script native for MLicenseRecord.getUnit (inferred from the symbol name), same shape as the course-record variant but with license-record callees.
 * func_001724F0 builds the context handle, whose object keeps a lookup table at +0x10; the name string comes from vtable slot 0x18 of args[0]
 * and func_004323D0(table, name) finds the entry. If found, func_00171488 wraps it into a handle that is stored into ret (retain new,
 * release old) and func_001711F0 destroys it. Nothing happens when argc <= 0. */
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

extern char D_00690BD8[];

extern "C" void func_001711F0(void *ret, int ctx) throw();
extern "C" void func_00171488(void *ret, void *ctx) throw();
extern "C" void func_00172498(void *ret, int ctx) throw();
extern "C" void func_001724F0(void *ret, void *ctx) throw();
extern "C" s32 func_004323D0(Obj *o, const char *name) throw();
extern "C" void func_00326798(void *p, s32 size, s32 align, const char *name) throw();
extern "C" void RefCounter__retain(void *p) throw();
extern "C" void RefCounter__release(void *p) throw();
extern "C" struct S00659988 *func_005C11A8(void) throw();

static inline void str_release(Str *nameStr) {
    Rep *q = (Rep *)(nameStr->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        func_00326798(q, size, 4, func_005C11A8()->name);
    }
}

static inline const char *c_str(Str *t) {
    s32 len = *(s32 *)(t->p - 0x10);
    if (len == 0) return D_00690BD8;
    t->p[len] = 0;
    return t->p;
}

extern "C" void MLicenseRecord__getUnit(void **ret, void *ctx, s32 argc, void **args) {
    if (argc > 0) {
        Handle handle;
        Str nameStr;
        Str *namePtr;
        int unit;

        func_001724F0(&handle, ctx);
        {
            Obj *o = *(Obj **)args;
            Obj *table = *(Obj **)((char *)handle.p + 0x10);
            VEntry *e;
            namePtr = &nameStr;
            e = (VEntry *)(o->vtbl + 0x18);
            e->fn(namePtr, (char *)o + e->delta);
            unit = func_004323D0(table, c_str(namePtr));
        }
        str_release(namePtr);
        func_00172498(&handle, 2);
        if (unit != 0) {
            func_00171488(&handle, (void *)unit);
            if ((void *)ret != (void *)&handle) {
                void *p = handle.p;
                if (p != 0) {
                    RefCounter__retain(p);
                }
                if (*ret != 0) {
                    RefCounter__release(*ret);
                }
                *ret = p;
            }
            func_001711F0(&handle, 2);
        }
    }
}
