extern "C" void mTextActor__initHandleFromCast(void *);
extern "C" void mTextActorHandle__destroy(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" int adhoc__readWordAt0x10_002FE250(int);

struct Target {
    char pad0[0x1C];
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

extern "C" void MTextActor__set_start_point(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        A a;
        B b;
        mTextActor__initHandleFromCast(&a);
        hInt__initHandleFromCast(&b, name);
        Target *t = a.p;
        t->value = adhoc__readWordAt0x10_002FE250(get(&b));
        HInt__dtor(&b, 2);
        mTextActorHandle__destroy(&a, 2);
    }
}
