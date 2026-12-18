#include "types.h"

struct RefCounter {
    s32 ref;
};

struct Lst {
    char pad0[0x14];
    s32 *items;
    char pad1[0x8];
    s32 count;
};

struct Owner {
    char pad0[0x2C];
    Lst *lst;
};

/* Layout backed by mStringConst__construct.cpp:
 *   0x00: count (RefCounter)
 *   0x04: vtbl (mStringConst vtable)
 *   0x08: str (String member at 0x8)
 */
struct String {
    char *dat;
};

struct mStringConst {
    s32 count;
    void *vtbl;
    String str;
};

extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void mStringConst__execute(mStringConst *self, Owner *arg1) {
    s32 buf0[4];
    Lst *s2;
    s32 *s1;

    hString__allocateHandle(buf0, &self->str);
    s2 = arg1->lst;
    s1 = &s2->items[s2->count];
    if (s1 != buf0) {
        s32 newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        s32 oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    s2->count = s2->count + 1;
    hStringHandle__destroy(buf0, 2);
}
