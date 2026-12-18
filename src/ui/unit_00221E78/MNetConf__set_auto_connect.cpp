extern "C" void mNetConf__initHandleFromCast(void *);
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

extern "C" void MNetConf__set_auto_connect(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        A a;
        B b;
        mNetConf__initHandleFromCast(&a);
        hInt__initHandleFromCast(&b, name);
        VObj *o = a.p;
        VEntry *e = (VEntry *)(o->vtbl + 0x1E8);
        char *self = (char *)o + e->delta;
        int arg = adhoc__readWordAt0x10_002FE250(get(&b)) != 0;
        e->fn(self, arg);
        HInt__dtor(&b, 2);
        mNetConfHandle__destroy(&a, 2);
    }
}
