extern "C" void mUpdateContext__initHandleFromCast(void *, void *);
extern "C" void mUpdateContextHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" int adhoc__add0x10ToInput_00314920(int);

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

extern "C" void MUpdateContext__loadGpbFromMC(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        B b;
        A a;
        hString__initHandleFromCast(&b, name);
        A *pa = &a;
        mUpdateContext__initHandleFromCast(pa, arg1);
        VObj *o = pa->p;
        VEntry *e = (VEntry *)(o->vtbl + 0x1B8);
        char *self = (char *)o + e->delta;
        int arg = adhoc__add0x10ToInput_00314920(get(&b));
        e->fn(self, arg);
        mUpdateContextHandle__destroy(pa, 2);
        hStringHandle__destroy(&b, 2);
    }
}
