extern "C" void mDemonstration__initHandleFromCast(void *);
extern "C" void mDemonstrationHandle__destroy(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" int adhoc__readWordAt0x10_002FE250(int);

struct Target {
    char pad0[0x60];
    int value;
};

struct Owner {
    char pad0[0x10];
    Target *target;
};

struct A {
    Owner *p;
    int pad[3];
};

struct B {
    int v[4];
};

static inline int get(B *b) { return b->v[0]; }

extern "C" void MDemonstration__set_restart_from_beginning(void *arg0, void *arg1, int count, void *name)
{
    A a;
    B b;
    mDemonstration__initHandleFromCast(&a);
    Target *t = a.p->target;
    hInt__initHandleFromCast(&b, name);
    t->value = adhoc__readWordAt0x10_002FE250(get(&b)) != 0;
    HInt__dtor(&b, 2);
    mDemonstrationHandle__destroy(&a, 2);
}
