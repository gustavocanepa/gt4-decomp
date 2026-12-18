extern "C" void mFadeActor__initHandleFromCast(void *);
extern "C" void mFadeActorHandle__destroy(void *, int);
extern "C" void hFloat__initHandleFromCast(void *, void *);
extern "C" void HFloat__dtor(void *, int);
extern "C" float adhoc__readFloatAt0x10(int);

struct Target {
    char pad0[0x2C];
    float value;
    float value2;
};

struct A {
    Target *p;
    int pad[3];
};

struct B {
    int v[4];
};

static inline int get(B *b) { return b->v[0]; }

extern "C" void MFadeActor__set_over(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        A a;
        B b;
        mFadeActor__initHandleFromCast(&a);
        hFloat__initHandleFromCast(&b, name);
        Target *t = a.p;
        float f = adhoc__readFloatAt0x10(get(&b));
        t->value2 = f;
        t->value = f;
        HFloat__dtor(&b, 2);
        mFadeActorHandle__destroy(&a, 2);
    }
}
