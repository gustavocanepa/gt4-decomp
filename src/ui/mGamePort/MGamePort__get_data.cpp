/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct VEnt {
    short adj;
    short pad;
    s32 (*fn)(void *);
};

struct VTab {
    char pad[0x20];
    VEnt e;
};

struct Inner {
    VTab *vt;
};

struct Blob {
    short d[0x57];
};

struct Node {
    char pad0[0x10];
    s32 v10;
    Blob b;
};

struct Src {
    char pad0[0x10];
    Inner *in;
    Blob b;
};

extern "C" void mGameInputDataHandle__destroy(void *, int);
extern "C" void mGameInputData__allocateHandle(void *);
extern "C" void mGamePortHandle__destroy(void *, int);
extern "C" void mGamePort__initHandleFromCast(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);

extern "C" void MGamePort__get_data(void **arg0) {
    Src *a[4];
    Node *b[4];
    mGamePort__initHandleFromCast(a);
    Node **pb = b;
    mGameInputData__allocateHandle(pb);
    Node *d = pb[0];
    Src *s = a[0];
    Inner *in = s->in;
    VEnt *e = &in->vt->e;
    d->v10 = e->fn((char *)in + e->adj);
    d->b = s->b;
    if (arg0 != (void **)pb) {
        Node *nv = pb[0];
        if (nv != 0)
            RefCounter__retain(nv);
        if (*arg0 != 0)
            RefCounter__release(*arg0);
        *arg0 = nv;
    }
    mGameInputDataHandle__destroy(pb, 2);
    mGamePortHandle__destroy(a, 2);
}
