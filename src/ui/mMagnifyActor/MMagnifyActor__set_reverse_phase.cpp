extern "C" void mMagnifyActor__initHandleFromCast(void *);
extern "C" void mMagnifyActorHandle__destroy(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" int adhoc__readWordAt0x10_002FE250(int);

struct Target {
    char pad0[0x30];
    int value;
};

struct A {
    Target *p;
    int pad[3];
};

struct B {
    int v[4];
};

static inline int get(B *b) { return b->v[0]; }

extern "C" void MMagnifyActor__set_reverse_phase(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        A a;
        B b;
        mMagnifyActor__initHandleFromCast(&a);
        hInt__initHandleFromCast(&b, name);
        Target *t = a.p;
        t->value = adhoc__readWordAt0x10_002FE250(get(&b)) != 0;
        HInt__dtor(&b, 2);
        mMagnifyActorHandle__destroy(&a, 2);
    }
}
