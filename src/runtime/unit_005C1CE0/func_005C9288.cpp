#include "types.h"

struct Elem {
    void *p;
    s32 f4;
};

extern "C" void RefCounter__retain(void *arg0), RefCounter__release(void *arg0);
extern "C" void mCarGarageHandle__destroy(void *arg0, s32 arg1);
extern "C" s32 func_0057F238(s32 arg0, s32 arg1);

extern "C" void func_005C9288(Elem *arg0, Elem *arg1, u8 arg2) {
    volatile u8 flag = arg2;
    Elem *cur = arg0;
    Elem *prev = cur - 1;
    while (func_0057F238(arg1->f4, prev->f4) < 0) {
        if (cur != prev) {
            void *a = prev->p;
            if (a != 0) {
                RefCounter__retain(a);
            }
            void *b = cur->p;
            if (b != 0) {
                RefCounter__release(b);
            }
            cur->p = a;
        }
        cur->f4 = prev->f4;
        cur = prev;
        prev = cur - 1;
    }
    if (cur != arg1) {
        void *a = arg1->p;
        if (a != 0) {
            RefCounter__retain(a);
        }
        void *b = cur->p;
        if (b != 0) {
            RefCounter__release(b);
        }
        cur->p = a;
    }
    cur->f4 = arg1->f4;
    mCarGarageHandle__destroy(arg1, 2);
}
