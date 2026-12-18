/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Elem { void *p; };
struct Vec { int alloc; Elem *start,*finish,*limit; };
struct Obj { int ref; void *vt; int n; Vec *v; };
extern char hObject__vtable[],D_0069DE48[];
extern "C" int RefCounter__initWordAt0x0AndPointerAt0x4_00328438(void *);
extern "C" void *adhoc__allocateAligned(long,int,const char *);
extern "C" const char **HObject__tf();
extern "C" Elem *func_005EC5E0(Elem *,Elem *,Elem *,int);
static inline Elem *copy(Elem *first,Elem *last,Elem *p) {
 int sp[4]; sp[0]=(int)p; return func_005EC5E0(first,last,p,0);
}
extern "C" void hObject__structor_1(Obj *self,Obj *other) {
  int spare[4];
  RefCounter__initWordAt0x0AndPointerAt0x4_00328438(self);
  self->vt=hObject__vtable;
  self->n=other->n;
  self->v=0;
  if(other->v) {
    Vec *v=(Vec *)adhoc__allocateAligned(0x100,4,D_0069DE48);
    Vec *src=other->v;
    int bytes=(((int)src->finish-(int)src->start)>>2)*4;
    v->start=0; v->finish=0; v->limit=0;
    Elem *p=(Elem *)adhoc__allocateAligned(bytes,4,*HObject__tf());
    v->start=p;
    v->limit=(Elem *)((char *)p+bytes);
    v->finish=p;
    v->finish=copy(src->start,src->finish,p);
    self->v=v;
  }
}
