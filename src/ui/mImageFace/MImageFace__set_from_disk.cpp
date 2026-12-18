/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Face { char pad[0xc8]; unsigned int unused:1; unsigned int flag:1; unsigned int rest:30; };
struct Obj { int pad; char *vtbl; };
struct VEntry { short delta, index; int (*fn)(void *); };
extern "C" void mImageFace__initHandleFromCast(void *, void *) throw();
extern "C" void mImageFaceHandle__destroy(void *, int) throw();
static inline int getbool(Obj *o) {
    VEntry *e = (VEntry *)(o->vtbl + 0x58);
    return e->fn((char *)o + e->delta);
}
extern "C" void MImageFace__set_from_disk(void *ret, void *ctx, int n, Obj **args) {
    if (n > 0) {
        Face *h[4];
        mImageFace__initHandleFromCast(h, ctx);
        Face *f = h[0];
        int b = getbool(*args);
        f->flag = b != 0;
        mImageFaceHandle__destroy(h, 2);
    }
}
