/* compiler: ee-gcc2.96-no-strict-aliasing */
struct W { int x; char *vt; };
struct H { W *p; char pad[12]; };
struct Temp { int x; char pad[12]; };
struct E70 { short d,i; W **(*fn)(void *,int); };
struct E58 { short d,i; int (*fn)(void *); };
extern "C" void mSliderBarHandle__destroy(void *,int) throw();
extern "C" void mSliderBar__initHandleFromCast(void *,void *) throw();
extern "C" int ui__readWordAt0xD0(void *);
extern "C" int ui__readWordAt0xD4Minus0x1(void *);
extern "C" void func_002DFA10(void *,int,int);
extern "C" void hArrayHandle__destroy(void *,int);
extern "C" void hArray__initHandleFromCast(void *,void *);
extern "C" void *func_002EEEB0(void *,void *,void *);
extern "C" void hArray__allocateHandle_002EFBF0(void *);
extern "C" void HInt__dtor(void *,int);
extern "C" void adhoc__boxInt(void *,int);
extern "C" void RefHandle__destroy_00309378(void *,int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
static inline int get(W *o,int i) {
 E70 *e=(E70 *)(o->vt+0x70);
 W *p=*e->fn((char *)o+e->d,i);
 E58 *f=(E58 *)(p->vt+0x58);
 return f->fn((char *)p+f->d);
}
extern "C" void MSliderBar__get_range(H *out,void *arg1,int count,void *arg3) {
 H h;
 H a;
 if(count>0) {
  hArray__initHandleFromCast(&h,arg3);
  H *pa=&a;
  mSliderBar__initHandleFromCast(pa,arg1);
  W *p=pa->p;
  int lo=get(h.p,0);
  int hi=get(h.p,1);
  func_002DFA10(p,lo,hi);
  mSliderBarHandle__destroy(pa,2);
  hArrayHandle__destroy(&h,2);
  return;
 } else {
  H result;
  Temp t,v,w;
  mSliderBar__initHandleFromCast(&h,arg1);
  H *pr=&result;
  hArray__allocateHandle_002EFBF0(pr);
  W *p=pr->p;
  Temp *pt=&t;
  int value=ui__readWordAt0xD0(h.p);
  Temp *pv=&v;
  adhoc__boxInt(pv,value);
  func_002EEEB0(pt,p,pv);
  RefHandle__destroy_00309378(pt,2);
  HInt__dtor(pv,2);
  W * p_2 = pr->p;
  value=ui__readWordAt0xD4Minus0x1(h.p);
  Temp *pw=&w;
  adhoc__boxInt(pw,value);
  func_002EEEB0(pt,p_2,pw);
  RefHandle__destroy_00309378(pt,2);
  HInt__dtor(pw,2);
  if(out!=pr) {
   W *q=pr->p;
   if(q) RefCounter__retain(q);
   if(out->p) RefCounter__release(out->p);
   out->p=q;
  }
  hArrayHandle__destroy(pr,2);
  mSliderBarHandle__destroy(&h,2);
 }
}
