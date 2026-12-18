/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Handle { void *p; char pad[12]; };
struct Floats { float a,b; char pad[8]; };
extern "C" void mTextFace__initHandleFromCast(Handle *,void *) throw();
extern "C" void mTextFaceHandle__destroy(Handle *,int) throw();
extern "C" void func_002452A8(void *,float *,float *);
extern "C" void hArray__allocateHandle_002EFBF0(Handle *);
extern "C" void adhoc__boxFloat(Handle *,float);
extern "C" Handle *func_002EEEB0(Handle *,void *,Handle *);
extern "C" void RefHandle__destroy_00309378(Handle *,int);
extern "C" void HFloat__dtor(Handle *,int);
extern "C" void hArrayHandle__destroy(Handle *,int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void MTextFace__getTextSize(Handle *dst,void *arg1) {
 Handle h;
 Floats f;
 Handle res,ret,x,y;
 Handle *pr,*pt;
 void *p;
 mTextFace__initHandleFromCast(&h,arg1);
 func_002452A8(h.p,&f.a,&f.b);
 pr = &res;
 hArray__allocateHandle_002EFBF0(pr);
 p = pr->p;
 {
 Handle *pf = &x;
 pt = &ret;
 adhoc__boxFloat(pf,f.a);
 func_002EEEB0(pt,p,pf);
 RefHandle__destroy_00309378(pt,2);
 HFloat__dtor(pf,2);
 }
 p = pr->p;
 {
 Handle *pf = &y;
 adhoc__boxFloat(pf,f.b);
 func_002EEEB0(pt,p,pf);
 RefHandle__destroy_00309378(pt,2);
 HFloat__dtor(pf,2);
 }
 if (dst != pr) {
  void *q = pr->p;
  if (q) RefCounter__retain(q);
  if (dst->p) RefCounter__release(dst->p);
  dst->p = q;
 }
 hArrayHandle__destroy(pr,2);
 mTextFaceHandle__destroy(&h,2);
}
