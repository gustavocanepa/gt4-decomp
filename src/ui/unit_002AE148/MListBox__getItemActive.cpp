#include "types.h"

struct Handle {
    void *p;
    char pad[0xC];
};

struct VEntry {
    short delta;
    short index;
    s32 (*fn)(void *);
};

struct VObj {
    char pad0[4];
    VEntry *vtbl;
};

extern "C" void mListBoxHandle__destroy(void *arg0, int arg1);
extern "C" void mListBox__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 mListBox__getItemActive(void *a, s32 b);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, bool arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);

static inline s32 vcall(VObj *o) {
    VEntry *e = &o->vtbl[11];
    return e->fn((char *)o + e->delta);
}

extern "C" void MListBox__getItemActive(void **arg0, void *arg1, s32 arg2, VObj **arg3) {
    if (arg2 == 1) {
        Handle o;
        Handle h;
        Handle *ph;
        void *op;
        bool b;
        mListBox__initHandleFromCast(&o, arg1);
        op = o.p;
        b = mListBox__getItemActive(op, vcall(*arg3)) != 0;
        ph = &h;
        adhoc__boxInt(ph, b);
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
        HInt__dtor(ph, 2);
        mListBoxHandle__destroy(&o, 2);
    }
}
