extern "C" void hFloat__initHandleFromCast(void *b, void *value);
extern "C" void HFloat__dtor(void *b, int in_chrg);
extern "C" float adhoc__readFloatAt0x10(int v);
extern "C" void mCarModel__initHandleFromCast(void *a, void *self);
extern "C" void mCarModelHandle__destroy(void *a, int in_chrg);
extern "C" void gamedata__writeFloatAt0x8C(void *obj, float v);

struct A {
    void *p;
    int pad[3];
};

struct B {
    int v[4];
};

static inline void *obj(A *a) { return a->p; }

extern "C" void MCarModel__set_additionalModelScale(void *arg0, void *self, void *arg2, void *value)
{
    B b;
    A a;
    hFloat__initHandleFromCast(&b, value);
    mCarModel__initHandleFromCast(&a, self);
    void *o = obj(&a);
    gamedata__writeFloatAt0x8C(o, adhoc__readFloatAt0x10(b.v[0]));
    mCarModelHandle__destroy(&a, 2);
    HFloat__dtor(&b, 2);
}
