/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Obj { int f0; void *vt; char pad8[0x18]; int f20; float f24,f28,f2C; int n30,n34,n38; };
extern char mBlockTransition__vtable[];
extern "C" void *mTransition__structor_0(Obj *);
extern "C" int func_005792D8(int *);
extern "C" int func_0027AE48(Obj *);
extern "C" int mBlockTransition__construct(Obj *self,int x,int y) {
    mTransition__structor_0(self);
    self->vt=mBlockTransition__vtable;
    func_005792D8(&self->f20);
    self->f24=0.125f;
    self->f28=2.0f;
    self->n30=x;
    self->n34=y;
    self->f2C=0x1.11111p-3f;
    self->n38=0;
    return func_0027AE48(self);
}
