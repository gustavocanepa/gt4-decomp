extern "C" void mMemoryCardFile__initHandleFromCast(void *);
extern "C" void mMemoryCardFileHandle__destroy(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" int adhoc__readWordAt0x10_002FE250(int);
extern "C" void func_001CC130(void *obj, bool on);

struct Owner {
    char pad0[0x10];
    void *target;
};

struct A {
    Owner *p;
    int pad[3];
};

struct B {
    int v[4];
};

static inline int get(B *b) { return b->v[0]; }

extern "C" void MMemoryCardFile__setNewFile(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        A a;
        B b;
        mMemoryCardFile__initHandleFromCast(&a);
        hInt__initHandleFromCast(&b, name);
        func_001CC130(a.p->target, adhoc__readWordAt0x10_002FE250(get(&b)) != 0);
        HInt__dtor(&b, 2);
        mMemoryCardFileHandle__destroy(&a, 2);
    }
}
