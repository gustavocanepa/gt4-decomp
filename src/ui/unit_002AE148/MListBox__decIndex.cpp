struct Ref { char *p; int pad[3]; };
struct Obj { char *p; int pad[3]; };
struct VE { short delta; short idx; int (*fn)(void *); };
struct Hold { char *vt; };

extern "C" void mListBoxHandle__destroy(void *arg0, int arg1) throw();
extern "C" void mListBox__initHandleFromCast(void *arg0) throw();
extern "C" int func_002B3C88(char *self, int count);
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

extern "C" void MListBox__decIndex(Ref *out, int a1, int count, Hold **a3) {
    Obj o;
    Ref r;
    mListBox__initHandleFromCast(&o);
    int v = 1;
    if (count > 0) {
        char *obj = (char *)*a3;
        VE *ve = (VE *)(*(char **)(obj + 4) + 0x58);
        v = ve->fn(obj + ve->delta);
    }
    adhoc__boxInt(&r, func_002B3C88(o.p, v) != 0);
    assign(out, &r);
    HInt__dtor(&r, 2);
    mListBoxHandle__destroy(&o, 2);
}
