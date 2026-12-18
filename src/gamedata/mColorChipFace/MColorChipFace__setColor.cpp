extern "C" void mColorChipFace__initHandleFromCast(void *);
extern "C" void mColorChipFaceHandle__destroy(void *, int);
extern "C" void hArray__initHandleFromCast(void *, void *);
extern "C" void hArrayHandle__destroy(void *, int);

struct Target;

extern "C" void func_001588C8(Target *t, void *b);

struct A {
    Target *p;
    int pad[7];
};

struct B {
    int v[4];
};

extern "C" void MColorChipFace__setColor(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        A a;
        B b;
        mColorChipFace__initHandleFromCast(&a);
        Target *t = a.p;
        hArray__initHandleFromCast(&b, name);
        func_001588C8(t, &b);
        hArrayHandle__destroy(&b, 2);
        mColorChipFaceHandle__destroy(&a, 2);
    }
}
