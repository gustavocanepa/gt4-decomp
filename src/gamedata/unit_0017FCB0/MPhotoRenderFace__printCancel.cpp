extern "C" void mPhotoRenderFace__initHandleFromCast(void *);
extern "C" void mPhotoRenderFaceHandle__destroy(void *, int);
extern "C" void func_0019A928(int, int);
extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" void mRenderContextHandle__destroy(void *, int);

struct B {
    int v[4];
};

static inline int get(B *b) { return b->v[0]; }

extern "C" void MPhotoRenderFace__printCancel(void *arg0, void *arg1, void *arg2, void *arg3)
{
    int a[8];
    B b;
    int x;

    mPhotoRenderFace__initHandleFromCast(a);
    x = a[0];
    mRenderContext__initHandleFromCast(&b, arg3);
    func_0019A928(x, get(&b));
    mRenderContextHandle__destroy(&b, 2);
    mPhotoRenderFaceHandle__destroy(a, 2);
}
