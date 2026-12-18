extern "C" void mRotateActor__initHandleFromCast(void *);
extern "C" void mRotateActorHandle__destroy(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" int adhoc__readWordAt0x10_002FE250(int);

struct Target {
    char pad0[0x2C];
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

extern "C" void MRotateActor__set_out(void *arg0, void *arg1, int count, void *name)
{
    A a;
    B b;
    mRotateActor__initHandleFromCast(&a);
    int v = 1;
    if (count > 0) {
        hInt__initHandleFromCast(&b, name);
        v = adhoc__readWordAt0x10_002FE250(get(&b)) != 0;
        HInt__dtor(&b, 2);
    }
    Target *t = a.p;
    t->value = v;
    mRotateActorHandle__destroy(&a, 2);
}
