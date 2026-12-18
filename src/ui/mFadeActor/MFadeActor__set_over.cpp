extern "C" void func_0020B398(void *);
extern "C" void func_0020B340(void *, int);
extern "C" void func_002F7BC0(void *, void *);
extern "C" void HFloat__dtor(void *, int);
extern "C" float func_002F9158(int);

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
        func_0020B398(&a);
        func_002F7BC0(&b, name);
        Target *t = a.p;
        float f = func_002F9158(get(&b));
        t->value2 = f;
        t->value = f;
        HFloat__dtor(&b, 2);
        func_0020B340(&a, 2);
    }
}
