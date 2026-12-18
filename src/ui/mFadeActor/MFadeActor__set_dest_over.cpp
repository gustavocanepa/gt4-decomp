extern "C" void mFadeActor__initHandleFromCast(void *);
extern "C" void mFadeActorHandle__destroy(void *, int);
extern "C" void hFloat__initHandleFromCast(void *, void *);
extern "C" void HFloat__dtor(void *, int);
extern "C" float adhoc__readFloatAt0x10(int);

struct Target {
    char pad0[0x30];
    float value;
};

struct A {
    Target *p;
    int pad[3];
};

struct B {
    int v[4];
};

static inline int get(B *b) { return b->v[0]; }

extern "C" void MFadeActor__set_dest_over(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        A a;
        B b;
        mFadeActor__initHandleFromCast(&a);
        hFloat__initHandleFromCast(&b, name);
        Target *t = a.p;
        t->value = adhoc__readFloatAt0x10(get(&b));
        HFloat__dtor(&b, 2);
        mFadeActorHandle__destroy(&a, 2);
    }
}
