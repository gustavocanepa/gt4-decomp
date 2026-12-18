/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Obj { int word; void *vt; char pad[0xe8]; int member; int a,b,c; };
extern char mProgressFace__vtable[];
extern "C" void *mImageFace__construct(Obj *);
extern "C" int mProgressHandle__initRetained(void *, void *);
extern "C" int mProgressFace__construct(Obj *self) {
    mImageFace__construct(self);
    self->vt = mProgressFace__vtable;
    void *zero = 0;
    mProgressHandle__initRetained(&self->member, &zero);
    self->a = 0;
    self->b = 0;
    self->c = 0;
}
