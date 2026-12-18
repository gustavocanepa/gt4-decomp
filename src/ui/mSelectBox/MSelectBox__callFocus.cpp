extern "C" void mSelectBox__initHandleFromCast(void *);
extern "C" void mSelectBoxHandle__destroy(void *, int);
extern "C" void mRootWindow__initHandleFromCast(void *, void *);
extern "C" void mRootWindowHandle__destroy(void *, int);
extern "C" void func_002DB300(void *obj, int value);

struct A {
    void *p;
    int pad[7];
};

struct B {
    int v[4];
};

static inline int get(B *b) { return b->v[0]; }

extern "C" void MSelectBox__callFocus(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        A a;
        B b;
        mSelectBox__initHandleFromCast(&a);
        void *obj = a.p;
        mRootWindow__initHandleFromCast(&b, name);
        func_002DB300(obj, get(&b));
        mRootWindowHandle__destroy(&b, 2);
        mSelectBoxHandle__destroy(&a, 2);
    }
}
