/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned char u8;

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
};

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *, const char *);
};

struct VObj {
    char pad0[4];
    char *vtbl;
};

struct A {
    VObj *p;
    int pad[3];
};

struct B {
    int v[4];
};

extern char D_006980F0[];

extern "C" void mNetConfHandle__destroy(void *arg0, int arg1) throw();
extern "C" void mNetConf__initHandleFromCast(void *arg0, void *arg1) throw();
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *arg0);

static inline int get(B *b) {
    return b->v[0];
}

extern "C" void MNetConf__set_gateway(void *arg0, void *arg1, s32 arg2, void *arg3) {
    if (arg2 > 0) {
        A a;
        B b;
        mNetConf__initHandleFromCast(&a, arg1);
        hString__initHandleFromCast(&b, arg3);
        VObj *o = a.p;
        VEntry *e = (VEntry *)(o->vtbl + 0x228);
        char *self = (char *)o + e->delta;
        Str *s = (Str *)adhoc__add0x10ToInput_00314920((u8 *)get(&b));
        const char *v = D_006980F0;
        s32 len = ((Rep *)s->p)[-1].len;
        if (len != 0) {
            s->p[len] = 0;
            v = s->p;
        }
        e->fn(self, v);
        hStringHandle__destroy(&b, 2);
        mNetConfHandle__destroy(&a, 2);
    }
}
