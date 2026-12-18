#include "types.h"

struct Handle {
    void *p;
    char pad[0xC];
};

struct Dest {
    s32 w[8];
};

extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" void *gamedata__readWordAt0x14_00147D80(void *arg0);
extern "C" void *race__passWordAt0x490AsSecondArg_00441248(void *arg0);
extern "C" void *race__readDoublewordAt0x0(void *arg0);
extern "C" int func_00448820(void *arg0, Dest *dest);
extern "C" s32 func_00448980(Dest *arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, int arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);

static inline void assign(void **dst, Handle *ph) {
    if ((void *)dst != (void *)ph) {
        void *p = ph->p;
        if (p != 0) {
            RefCounter__retain(p);
        }
        if (*dst != 0) {
            RefCounter__release(*dst);
        }
        *dst = p;
    }
}

extern "C" void MCarGarage__isChangeWheelDisabled(void **arg0, void *arg1) {
    Handle h0;
    Dest d;
    Handle h;
    mCarGarage__initHandleFromCast(&h0, arg1);
    if (func_00448820(race__readDoublewordAt0x0(race__passWordAt0x490AsSecondArg_00441248(gamedata__readWordAt0x14_00147D80(h0.p))), &d) != 0) {
        s32 v = func_00448980(&d);
        Handle *ph = &h;
        adhoc__boxInt(ph, v != 0);
        assign(arg0, ph);
        HInt__dtor(ph, 2);
    } else {
        Handle *ph = &h;
        adhoc__boxInt(ph, 0);
        assign(arg0, ph);
        HInt__dtor(ph, 2);
    }
    mCarGarageHandle__destroy(&h0, 2);
}
