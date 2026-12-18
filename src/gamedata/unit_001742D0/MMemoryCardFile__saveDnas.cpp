/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Ref { char *p; int pad[3]; };
struct Cb { void *vtbl; void *fn; char *p; int pad; };
struct Pair { int a; int b; int pad[2]; };
struct VE { short delta; short idx; int (*fn)(void *, void *, void *, void *); };
struct Svc { char pad0[0x10]; char *obj; };

extern char D_0065CDE0[];
extern char D_0065CE00[];

extern "C" void mMemoryCardFileHandle__destroy(void *arg0, int arg1) throw();
extern "C" void mMemoryCardFile__initHandleFromCast(void *arg0, void *arg1) throw();
extern "C" void mMemoryCardManagerHandle__destroy(void *arg0, int arg1);
extern "C" void mMemoryCardManager__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mDnasInstHandle__destroy(void *arg0, int arg1);
extern "C" void mDnasInst__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_001742F0(void *);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, int arg1);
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

extern "C" void MMemoryCardFile__saveDnas(Ref *out, void *a1, int count, char *a3) {
    if (count >= 3) {
        Ref a;
        Ref b;
        Ref d;
        Ref e;
        Cb c;
        Pair f;
        Ref r;
        mMemoryCardFile__initHandleFromCast(&a, a1);
        Ref *pb = &b;
        mMemoryCardManager__initHandleFromCast(pb, a3);
        Ref *pd = &d;
        hString__initHandleFromCast(pd, a3 + 4);
        Ref *pe = &e;
        mDnasInst__initHandleFromCast(pe, a3 + 8);
        Cb *pc = &c;
        void *fnp = (void *)func_001742F0;
        char *t = pb->p + 0x10;
        pc->vtbl = D_0065CDE0;
        c.fn = fnp;
        c.p = t;
        Pair *pf = &f;
        char *eo = pe->p + 0x10;
        int fa = *(int *)(eo + 4);
        int fb = *(int *)(eo + 8);
        pf->a = fa;
        f.b = fb;
        char *obj = *(char **)(a.p + 0x10);
        VE *ve = (VE *)(*(char **)(obj + 0x4C) + 0x18);
        adhoc__boxInt(&r, ve->fn(obj + ve->delta, *(void **)(pb->p + 0x1C), pf, pc) == 0);
        assign(out, &r);
        HInt__dtor(&r, 2);
        pc->vtbl = D_0065CE00;
        mDnasInstHandle__destroy(pe, 2);
        hStringHandle__destroy(pd, 2);
        mMemoryCardManagerHandle__destroy(pb, 2);
        mMemoryCardFileHandle__destroy(&a, 2);
    } else {
        Ref r;
        adhoc__boxInt(&r, 0);
        assign(out, &r);
        HInt__dtor(&r, 2);
    }
}
