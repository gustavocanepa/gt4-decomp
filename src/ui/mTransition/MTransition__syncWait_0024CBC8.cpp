extern "C" void mTransition__initHandleFromCast(void *h);
extern "C" void mTransitionHandle__destroy(void *h, int in_chrg);
extern "C" void mRenderContext__initHandleFromCast(void *s, void *name);
extern "C" void mRenderContextHandle__destroy(void *s, int in_chrg);

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *, int);
};

struct Target {
    int pad0;
    VEntry *vt;
};

struct Handle {
    Target *p;
    int pad[3];
};

struct Str {
    int v[4];
};

static inline int first(Str *s) { return s->v[0]; }

extern "C" void MTransition__syncWait(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        Handle h;
        Str s;
        mTransition__initHandleFromCast(&h);
        mRenderContext__initHandleFromCast(&s, name);
        Target *t = h.p;
        VEntry *e = &t->vt[54];
        e->fn((char *)t + e->delta, first(&s));
        mRenderContextHandle__destroy(&s, 2);
        mTransitionHandle__destroy(&h, 2);
    }
}
