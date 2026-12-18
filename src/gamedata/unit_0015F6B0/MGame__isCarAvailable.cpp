/* Script method isCarAvailable(name): resolves the car name in args[0] to an index (func_00447BB8; nothing is returned when it is -1), asks the car table in the game data at +0x36550 (func_0042EAC8) whether that car is available and returns the answer as a script number through *out. Sibling of isCourseAvailable (func_0042EAE8, course index). 'Available' is taken from the method name. */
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

union StrOrHandle {
    Str s;
    Handle res;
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

extern char D_006901F0[];

extern "C" void mGameHandle__destroy(void *arg0, int arg1) throw();
extern "C" void *mGame__initHandleFromCast(void *arg0, void *arg1) throw();
extern "C" void HInt__dtor(void *arg0, int arg1) throw();
extern "C" void adhoc__boxInt(void *arg0, void *arg1) throw();
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name) throw();
extern "C" void RefCounter__retain(void *p) throw();
extern "C" void RefCounter__release(void *p) throw();
extern "C" int func_0042EAC8(void *arg0, void *arg1) throw();
extern "C" s32 func_00447BB8(s32 arg0) throw();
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
    if (len == 0) return D_006901F0;
    t->p[len] = 0;
    return t->p;
}

extern "C" void MGame__isCarAvailable(void **out, void *object, s32 argCount, void **args) {
    if (argCount > 0) {
        union StrOrHandle scratch;
        Handle h;
        Handle *gameHandle;

        {
            Obj *o = *(Obj **)args;
            VEntry *e;
            e = (VEntry *)(o->vtbl + 0x18);
            e->fn(&scratch.s, (char *)o + e->delta);
        }
        s32 carIndex = func_00447BB8((s32)c_str(&scratch.s));
        str_release(&scratch.s);
        if (carIndex != -1) {
            gameHandle = &h;
            mGame__initHandleFromCast(gameHandle, object);
            Obj *gameData = *(Obj **)((char *)gameHandle->p + 0x10);
            int answer = func_0042EAC8((char *)gameData + 0x36550, (void *)carIndex);
            adhoc__boxInt(&scratch.res, (void *)answer);
            if ((void *)out != (void *)&scratch.res) {
                void *p = scratch.res.p;
                if (p != 0) {
                    RefCounter__retain(p);
                }
                if (*out != 0) {
                    RefCounter__release(*out);
                }
                *out = p;
            }
            HInt__dtor(&scratch.res, 2);
            mGameHandle__destroy(gameHandle, 2);
        }
    }
}
