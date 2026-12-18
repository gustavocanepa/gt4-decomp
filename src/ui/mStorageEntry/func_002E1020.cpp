typedef int s32;
typedef long long s64;
extern "C" void *mStorageEntry__initHandleFromCast(void *);
extern "C" void mStorageEntryHandle__destroy(void *, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

struct Obj {
    char pad0[0x10];
    s64 bits;
};
struct A {
    Obj *p;
    s32 pad[3];
};

extern "C" void func_002E1020(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    A a;
    s32 b4[4];
    mStorageEntry__initHandleFromCast(&a);
    s32 *b = b4;
    adhoc__boxInt(b, (s32)(a.p->bits >> 6) & 7);
    if (arg0 != b) {
        s32 newVal = b[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        s32 oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(b, 2);
    mStorageEntryHandle__destroy(&a, 2);
}
