/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Ref { char *p; int pad[3]; };

extern "C" void func_002EAC30(Ref *, void *, int) throw();
extern "C" void func_002EAEF0(void *, Ref *) throw();
extern "C" int func_002EB7A0(void *, int, Ref *) throw();
extern "C" void hModuleHandle__initRetained(void *, const int &);
extern "C" void hModuleHandle__copyRetained(void *, Ref *);
extern "C" void hModuleHandle__destroy(Ref *, int);
extern "C" void func_00306E00(Ref *, int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);

static inline void assign(Ref *d, Ref *s) {
    if (d != s) {
        char *q = s->p;
        if (q) RefCounter__retain(q);
        if (d->p) RefCounter__release(d->p);
        d->p = q;
    }
}

extern "C" void *func_002EC260(void *a0, void *a1, int a2) {
    Ref r0;
    Ref u;
    func_002EAC30(&r0, a1, a2);
    if (r0.p != 0 || (func_00306E00(&u, a2), assign(&r0, &u), hModuleHandle__destroy(&u, 2), func_002EAEF0(a1, &r0), func_002EB7A0(a1, a2, &r0) != 0)) {
        hModuleHandle__copyRetained(a0, &r0);
        hModuleHandle__destroy(&r0, 2);
    } else {
        hModuleHandle__initRetained(a0, 0);
        hModuleHandle__destroy(&r0, 2);
    }
    return a0;
}
