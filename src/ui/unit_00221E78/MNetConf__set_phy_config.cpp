extern "C" void mNetConf__initHandleFromCast(void *, void *);
extern "C" void mNetConfHandle__destroy(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" int adhoc__readWordAt0x10_002FE250(int);

struct VEntry { short delta; short index; void (*fn)(void *, int); };
struct VObj { char pad0[4]; char *vtbl; };

struct A {
    VObj *p;
    int pad[3];
};
struct B {
    int v[4];
};
static inline int get(B *b) { return b->v[0]; }

extern "C" void MNetConf__set_phy_config(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        B b;
        A a;
        hInt__initHandleFromCast(&b, name);
        A *pa = &a;
        mNetConf__initHandleFromCast(pa, arg1);
        VObj *o = pa->p;
        VEntry *e = (VEntry *)(o->vtbl + 0x288);
        char *self = (char *)o + e->delta;
        int arg = adhoc__readWordAt0x10_002FE250(get(&b));
        e->fn(self, arg);
        mNetConfHandle__destroy(pa, 2);
        HInt__dtor(&b, 2);
    }
}
