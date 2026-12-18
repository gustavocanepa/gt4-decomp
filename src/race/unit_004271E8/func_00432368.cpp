#include "types.h"
extern "C" void func_00431D80(void *p);
struct Root { virtual ~Root(); };
struct race__storeAddress0x687E10At0x0 : Root {
    race__storeAddress0x687E10At0x0();
    virtual ~race__storeAddress0x687E10At0x0();
};
struct Elem { char p[0x1F8]; };
struct D_00687A60 : race__storeAddress0x687E10At0x0 {
    Elem a[0x7D];
    D_00687A60();
    virtual ~D_00687A60();
};
D_00687A60::D_00687A60() {
    s32 n = 0x7C;
    Elem *p = a;
    do { func_00431D80(p); p++; n--; } while (n != -1);
}
