extern "C" void mFadeActor__initHandleFromCast(void *);
extern "C" void mFadeActorHandle__destroy(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" int adhoc__readWordAt0x10_002FE250(int);

struct Target {
    char pad0[0x38];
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

extern "C" void MFadeActor__set_repeat(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        A a;
        B b;
        mFadeActor__initHandleFromCast(&a);
        hInt__initHandleFromCast(&b, name);
        int v = adhoc__readWordAt0x10_002FE250(get(&b)) != 0;
        Target *t = a.p;
        t->value = v;
        HInt__dtor(&b, 2);
        mFadeActorHandle__destroy(&a, 2);
    }
}
