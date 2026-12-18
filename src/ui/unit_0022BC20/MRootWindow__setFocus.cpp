/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void mRootWindowHandle__destroy(void *, int) throw();
extern "C" void mRootWindow__initHandleFromCast(void *, void *) throw();
extern "C" void func_00235C80(char *, void *);
extern "C" void *mWidgetHandle__initRetained(void *, void *);
extern "C" void mWidgetHandle__destroy(void *, int);
struct Value { void *p; int pad[3]; };
extern "C" void MRootWindow__setFocus(void *arg0, void *arg1, int count, void **args) {
    char *a[4];
    Value b;
    Value temp;
    if (count > 0) {
        mRootWindow__initHandleFromCast(a, arg1);
        Value *pt = &temp;
        pt->p = args[0];
        Value *pb = &b;
        mWidgetHandle__initRetained(pb, pt);
        func_00235C80(a[0], pb->p);
        mWidgetHandle__destroy(pb, 2);
        mRootWindowHandle__destroy(a, 2);
    }
}
