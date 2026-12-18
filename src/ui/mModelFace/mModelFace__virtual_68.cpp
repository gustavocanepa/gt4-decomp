struct Ref { char *p; int pad[3]; };
struct Obj {
    char pad0[0x2BC];
    int f2BC;
    Ref r2C0;
};
extern "C" void mTextFace__noOp(void *);
extern "C" void RefHandle__initRetained_0021B5A0(Ref *, const int &);
extern "C" void RefHandle__destroy_0021B5D0(Ref *, int);
extern "C" void RefHandle__initRetained_002106E0(Ref *, const int &);
extern "C" void RefHandle__destroy_00210710(Ref *, int);
extern "C" void func_0021A828(void *, void *);
extern "C" void func_0021A858(void *, void *);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);

static inline void assign(Ref *d, Ref *s) {
    if (d != s) {
        char *q = s->p;
        if (q) RefCounter__retain(q);
        if (d->p) RefCounter__release(d->p);
        d->p = q;
    }
}

extern "C" void mModelFace__virtual_68(Obj *o) {
    char *c = (char *)o;
    Ref t;
    mTextFace__noOp(o);
    o->f2BC = 0;
    RefHandle__initRetained_0021B5A0(&t, 0);
    assign((Ref *)(c + 0x2C0), &t);
    RefHandle__destroy_0021B5D0(&t, 2);
    RefHandle__initRetained_0021B5A0(&t, 0);
    assign((Ref *)(c + 0x2C4), &t);
    RefHandle__destroy_0021B5D0(&t, 2);
    *(int *)(c + 0x2CC) = 0;
    Ref *d = (Ref *)(c + 0x2D0);
    RefHandle__initRetained_002106E0(&t, 0);
    assign(d, &t);
    RefHandle__destroy_00210710(&t, 2);
    RefHandle__initRetained_002106E0(&t, 0);
    assign((Ref *)(c + 0x2D4), &t);
    RefHandle__destroy_00210710(&t, 2);
    func_0021A828(c + 0xA0, c + 0x2E4);
    func_0021A858(c + 0xA0, c + 0x2F0);
}
