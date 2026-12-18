#include "types.h"

struct RefCounter;

struct Node {
    s32 p;
    f32 f;
};

extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void func_005C8E20(Node *arg0, Node *arg1, s8 arg2) {
    volatile s8 tag;
    Node *s1;
    Node *s2;
    s32 v;

    tag = arg2;
    s1 = arg0;
    s2 = s1 - 1;
    goto test;
    do {
        if (s1 != s2) {
            s32 t = s2->p;
            if (t != 0) {
                RefCounter__retain((RefCounter *)t);
            }
            s32 old = s1->p;
            if (old != 0) {
                RefCounter__release((RefCounter *)old);
            }
            s1->p = t;
        }
        s1->f = s2->f;
        s1 = s2;
        s2 = s1 - 1;
    test:
        v = arg1->f < s2->f;
    } while (v != 0);
    if (s1 != arg1) {
        s32 t = arg1->p;
        if (t != 0) {
            RefCounter__retain((RefCounter *)t);
        }
        s32 old = s1->p;
        if (old != 0) {
            RefCounter__release((RefCounter *)old);
        }
        s1->p = t;
    }
    s1->f = arg1->f;
    mCarGarageHandle__destroy(arg1, 2);
}
