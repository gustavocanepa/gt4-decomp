/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Obj { int x; char *vt; };
struct Entry { short delta; short index; void (*fn)(void *, int *, int *); };
extern char D_00618E40[];
extern "C" void func_001FD370(void *, int, int);
extern "C" void mRenderContextHandle__destroy(void *, int);
extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" int adhoc__readWordAt0x10_002FE250(void *);
extern "C" void MMovieFace__initialize(void *unused, int count, char *args) {
    void *buf0[4];
    void *buf1[4];
    int x, y;
    if (count >= 2) {
        hInt__initHandleFromCast(buf0, args);
        void **p = buf1;
        hInt__initHandleFromCast(p, args + 4);
        int a = adhoc__readWordAt0x10_002FE250(buf0[0]);
        int b = adhoc__readWordAt0x10_002FE250(p[0]);
        func_001FD370(D_00618E40, a, b);
        HInt__dtor(p, 2);
        HInt__dtor(buf0, 2);
    } else if (count == 1) {
        mRenderContext__initHandleFromCast(buf0, args);
        Obj *o = (Obj *)buf0[0];
        Entry *e = (Entry *)(o->vt + 0x200);
        e->fn((char *)o + e->delta, &x, &y);
        func_001FD370(D_00618E40, x, y);
        mRenderContextHandle__destroy(buf0, 2);
    }
}
