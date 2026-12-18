/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Obj { int count; char *vt; char pad[0xb8]; int n; float xy[2]; };
struct H { Obj *p; char pad[12]; };
struct Entry { short delta,idx; void *fn; };
extern "C" int mBlob__GetClassID();
extern "C" int hArray__GetClassID();
extern "C" int hObject__isInstanceOf(Obj *,int);
extern "C" void mGraphFace__initHandleFromCast(H *,H *) throw();
extern "C" void mGraphFaceHandle__destroy(H *,int) throw();
extern "C" void hArray__initHandleFromCast(H *,H *);
extern "C" void hArrayHandle__destroy(H *,int);
extern "C" int hArray__size(Obj *);
extern "C" void ui__writeWordAt0xC0_0029F790(Obj *,int);
extern "C" void func_0029F798(Obj *,void *);
extern "C" void *mBlob__initHandleFromCast(H *,H *);
extern "C" void mBlobHandle__destroy(H *,int);
extern "C" void hArray__allocateHandle_002EFBF0(H *);
extern "C" void adhoc__boxFloat(H *,float);
extern "C" H *func_002EEEB0(H *,Obj *,H *);
extern "C" void RefHandle__destroy_00309378(H *,int);
extern "C" void HFloat__dtor(H *,int);
extern "C" void RefCounter__retain(Obj *);
extern "C" void RefCounter__release(Obj *);
static inline H *index(Obj *o,int i) {
 Entry *e = &((Entry *)o->vt)[14];
 return ((H *(*)(void *,int))e->fn)((char *)o+e->delta,i);
}
static inline float value(Obj *o) {
 Entry *e = &((Entry *)o->vt)[12];
 return ((float (*)(void *))e->fn)((char *)o+e->delta);
}
static inline void assign(H *d,H *s) {
 if(d!=s) { Obj *p=s->p; if(p)RefCounter__retain(p); if(d->p)RefCounter__release(d->p); d->p=p; }
}
extern "C" void MGraphFace__get_points(H *out,H *ctx,int argc,H *args) {
 H self, a, row, b, result, x, y;
 mGraphFace__initHandleFromCast(&self,ctx);
 if(argc>0) {
  Obj *o=args->p;
  if(hObject__isInstanceOf(o,hArray__GetClassID())) {
   float *dst=self.p->xy;
   H *pa=&a;
   hArray__initHandleFromCast(pa,args);
   int i=0;
   int n=hArray__size(pa->p);
   ui__writeWordAt0xC0_0029F790(self.p,n);
   for(;i<n;) {
    H *pr=&row;
    hArray__initHandleFromCast(pr,index(pa->p,i++));
    float vx=value(index(pr->p,0)->p);
    float vy=value(index(pr->p,1)->p);
    dst[0]=vx;
    dst[1]=vy;
    dst+=2;
    hArrayHandle__destroy(pr,2);
   }
   hArrayHandle__destroy(pa,2);
  } else {
   Obj *o=args->p;
   if(hObject__isInstanceOf(o,mBlob__GetClassID())) {
    H *pa=&a;
    mBlob__initHandleFromCast(pa,args);
    void *data = ((struct { char pad[0x10]; void *p; } *)pa->p)->p;
    mBlobHandle__destroy(pa,2);
    if(data)func_0029F798(self.p,data);
   }
  }
 } else {
  int n=self.p->n;
  float *src=self.p->xy;
  H *pa=&a;
  hArray__allocateHandle_002EFBF0(pa);
  for(int i=0;i<n;i++) {
   H *pb=&b;
   H *res=&result;
   H *px=&x;
   H *py=&y;
   hArray__allocateHandle_002EFBF0(pb);
   Obj *o=pb->p;
   adhoc__boxFloat(px,src[0]);
   func_002EEEB0(res,o,px);
   RefHandle__destroy_00309378(res,2);
   HFloat__dtor(px,2);
   o=pb->p;
   float vy=src[1]; src+=2;
   adhoc__boxFloat(py,vy);
   func_002EEEB0(res,o,py);
   RefHandle__destroy_00309378(res,2);
   HFloat__dtor(py,2);
   func_002EEEB0(res,pa->p,pb);
   RefHandle__destroy_00309378(res,2);
   hArrayHandle__destroy(pb,2);
  }
  assign(out,pa);
  hArrayHandle__destroy(pa,2);
 }
 mGraphFaceHandle__destroy(&self,2);
}
