/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Ref { char *p; int pad[3]; };
struct Cb { void *vtbl; void *fn; char *p; int pad; };

extern char D_0065CDE0[];
extern char D_0065CE00[];

extern "C" void mMemoryCardManagerHandle__destroy(void *arg0, int arg1);
extern "C" void mMemoryCardManager__initHandleFromCast(void *arg0, void *arg1);
extern "C" int func_001CC848(void *a, void *b);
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

extern "C" void MMemoryCardFile__format(Ref *out, void *a1, int count, void *a3) {
    if (count > 0) {
        Ref b;
        Cb c;
        Ref r;
        mMemoryCardManager__initHandleFromCast(&b, a3);
        Cb *pc = &c;
        void *fnp = (void *)func_001742F0;
        char *t = b.p + 0x10;
        pc->vtbl = D_0065CDE0;
        c.fn = fnp;
        c.p = t;
        adhoc__boxInt(&r, func_001CC848(*(void **)(b.p + 0x1C), pc) != 0);
        assign(out, &r);
        HInt__dtor(&r, 2);
        pc->vtbl = D_0065CE00;
        mMemoryCardManagerHandle__destroy(&b, 2);
    } else {
        Ref r;
        adhoc__boxInt(&r, 0);
        assign(out, &r);
        HInt__dtor(&r, 2);
    }
}
