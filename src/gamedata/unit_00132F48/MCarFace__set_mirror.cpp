extern "C" void mCarFace__initHandleFromCast(void *);
extern "C" void mCarFaceHandle__destroy(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" int adhoc__readWordAt0x10_002FE250(int);

struct Target {
    char pad0[0x29C];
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

extern "C" void MCarFace__set_mirror(void *arg0, void *arg1, int count, void *name)
{
    A a;
    B b;
    mCarFace__initHandleFromCast(&a);
    hInt__initHandleFromCast(&b, name);
    Target *t = a.p;
    t->value = adhoc__readWordAt0x10_002FE250(get(&b)) != 0;
    HInt__dtor(&b, 2);
    mCarFaceHandle__destroy(&a, 2);
}
