extern "C" void mScrollWindow__initHandleFromCast(void *);
extern "C" void mScrollWindowHandle__destroy(void *, int);
extern "C" void mWidget__initHandleFromCast(void *, void *);
extern "C" void mWidgetHandle__destroy(void *, int);
extern "C" void func_002D2CB8(void *obj, int value);

struct A {
    void *p;
    int pad[7];
};

struct B {
    int v[4];
};

static inline int get(B *b) { return b->v[0]; }

extern "C" void MScrollWindow__warp(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        A a;
        B b;
        mScrollWindow__initHandleFromCast(&a);
        void *obj = a.p;
        mWidget__initHandleFromCast(&b, name);
        func_002D2CB8(obj, get(&b));
        mWidgetHandle__destroy(&b, 2);
        mScrollWindowHandle__destroy(&a, 2);
    }
}
