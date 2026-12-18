struct N { int v[3]; };
struct S { void *p; N n; };
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, void *);
extern "C" void RefHandle__destroy_00309378(void *, int);
extern "C" void RefHandle__initEmpty_0030BB18(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" int func_0032A228(void *, void *, const char *, int, void *);
extern "C" void func_005A6AB0(void *, const char *, void *) throw();

extern "C" void func_00435FD0(void *arg0, void *arg1, void *arg2) {
    S a;
    S b;
    RefHandle__initEmpty_0030BB18(&a);
    S *pb = &b;
    adhoc__boxInt(pb, arg2);
    if (&a != pb) {
        void *t = pb->p;
        if (t) RefCounter__retain(t);
        if (a.p) RefCounter__release(a.p);
        a.p = t;
    }
    HInt__dtor(pb, 2);
    if (func_0032A228(arg0, arg1, "getUsingLanguage", 1, &a)) {
    } else {
        func_005A6AB0(arg0, "JP", arg1);
    }
    if ((void *)&a != (void *)&a.n)
        RefHandle__destroy_00309378(&a, 2);
}
