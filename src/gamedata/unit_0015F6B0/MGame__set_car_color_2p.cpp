extern "C" void * mGame__initHandleFromCast(void *);
extern "C" void mGameHandle__destroy(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" int adhoc__readWordAt0x10_002FE250(int);

struct Sub {
    char pad0[0x48];
    int value;
};
struct Owner {
    char pad0[0x10];
    char *q;
};
struct A {
    Owner *p;
    int pad[3];
};
struct B {
    int v[4];
};
static inline int get(B *b) { return b->v[0]; }

extern "C" void MGame__set_car_color_2p(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        A a;
        B b;
        mGame__initHandleFromCast(&a);
        hInt__initHandleFromCast(&b, name);
        Sub *t = (Sub *)(a.p->q + 0x140);
        t->value = adhoc__readWordAt0x10_002FE250(get(&b));
        HInt__dtor(&b, 2);
        mGameHandle__destroy(&a, 2);
    }
}
