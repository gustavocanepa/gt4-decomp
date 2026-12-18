/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Vec { float x, y; int pad[2]; };
extern "C" void mImageFace__initHandleFromCast(void *, void *) throw();
extern "C" void mImageFaceHandle__destroy(void *, int) throw();
extern "C" void hFloat__initHandleFromCast(void *, void *);
extern "C" void HFloat__dtor(void *, int);
extern "C" float adhoc__readFloatAt0x10(void *);
extern "C" void func_002A3800(void *, int, Vec *);
extern "C" void MImageFace__set_texcoord_bottom(void *ret, void *ctx, int n, void *args) {
    if (n > 0) {
        void *h[4];
        void *v[4];
        Vec a, b;
        mImageFace__initHandleFromCast(h, ctx);
        void **pv = v;
        hFloat__initHandleFromCast(pv, args);
        float f = adhoc__readFloatAt0x10(*pv);
        Vec *pa = &a;
        Vec *pb = &b;
        pa->x = 0.0f;
        pa->y = f;
        pb->x = 1.0f;
        pb->y = f;
        func_002A3800(*h, 3, pa);
        func_002A3800(*h, 2, pb);
        HFloat__dtor(pv, 2);
        mImageFaceHandle__destroy(h, 2);
    }
}
