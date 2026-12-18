/* compiler: ee-gcc2.96-nogcse */
struct VE { short delta, index; int (*fn)(void *); };
struct VF { short delta, index; float (*fn)(void *); };
struct Value { int first; char *vt; };
struct Handle { void *p; char pad[12]; };
struct Data { float a,b; int pad; unsigned short end,n; short x[24]; float y[24],z[24]; };
struct Pair { float x,y; };
struct Curve { int n; Pair p[256]; };
extern "C" {
void mCarGarage__initHandleFromCast(Handle *,void *);
void mCarGarageHandle__destroy(Handle *,int);
char *gamedata__readWordAt0x14_00147D80(void *);
void *race__passWordAt0x490AsSecondArg_00441248(void *);
void func_004413C8(void *,void *);
int func_0034B960(void *,Handle *,Data *,void *);
void hArray__allocateHandle_002EFC48(Handle *,int);
Curve *func_00575DC8(int) throw();
Handle *HArray__operator_index(Handle *,int);
void mBlob__allocateHandle(Handle *,Curve *,int);
void mBlobHandle__destroy(Handle *,int);
void adhoc__boxFloat(Handle *,float);
void HFloat__dtor(Handle *,int);
void hArrayHandle__destroy(Handle *,int);
void RefCounter__retain(void *);
void RefCounter__release(void *);
}
static inline int geti(Value *p) { VE *e=(VE *)(p->vt+0x58); return e->fn((char *)p+e->delta); }
static inline float getf(Value *p) { VF *e=(VF *)(p->vt+0x60); return e->fn((char *)p+e->delta); }
extern "C" void MCarGarage__buildEngineCurveData(Handle *ret,void *arg,int argc,Value **argv) {
 Data d;
 Handle arr;
 Handle tmp;
 char spare[0x60];
 Handle h;
 char buf[0x600];
 int autoscale=1;
 void *newval;
 Handle *dst;
 Handle *hp=&h;
 mCarGarage__initHandleFromCast(hp,arg);
 char *ctx=gamedata__readWordAt0x14_00147D80(hp->p);
 mCarGarageHandle__destroy(hp,2);
 void *src=race__passWordAt0x490AsSecondArg_00441248(ctx);
 ctx+=0x4a0;
 func_004413C8(src,buf);
 Handle *ap=&arr;
 func_0034B960(buf,ap,&d,ctx);
 if(argc>0) autoscale=geti(argv[0])!=0;
 float lim1=1000.0f;
 if(argc>1) lim1=getf(argv[1]);
 float lim2=200.0f;
 if(argc>2) lim2=getf(argv[2]);
 hArray__allocateHandle_002EFC48(ap,6);
 int count=d.n;
 Curve *c=func_00575DC8(0x804);
 c->n=count;
 float scale=lim1;
 if(autoscale) scale=d.a; else if(scale<d.a) scale=d.a;
 for(int i=0;i<count;i++) {
  float *o=(float *)c+i*2;
  float x=float(d.x[i]-d.x[0])/float(d.end-d.x[0]);
  float y=d.y[i]/scale;
  o[1]=x;
  o[2]=y;
 }
 dst=HArray__operator_index(ap,0);
 Handle *tp=&tmp;
 mBlob__allocateHandle(tp,c,1);
 if(dst!=tp) { newval=tp->p; if(newval) RefCounter__retain(newval); if(dst->p) RefCounter__release(dst->p); dst->p=newval; }
 mBlobHandle__destroy(tp,2);
 c=func_00575DC8(0x804);
 c->n=count;
 scale=lim2;
 if(autoscale) scale=d.b; else if(scale<d.b) scale=d.b;
 for(int i=0;i<count;i++) {
  float *o=(float *)c+i*2;
  float x=float(d.x[i]-d.x[0])/float(d.end-d.x[0]);
  float y=d.z[i]/scale;
  o[1]=x;
  o[2]=y;
 }
 dst=HArray__operator_index(ap,1);
 mBlob__allocateHandle(tp,c,1);
 if(dst!=tp) { newval=tp->p; if(newval) RefCounter__retain(newval); if(dst->p) RefCounter__release(dst->p); dst->p=newval; }
 mBlobHandle__destroy(tp,2);
 dst=HArray__operator_index(ap,2);
 adhoc__boxFloat(tp,d.a);
 if(dst!=tp) { newval=tp->p; if(newval) RefCounter__retain(newval); if(dst->p) RefCounter__release(dst->p); dst->p=newval; }
 HFloat__dtor(tp,2);
 dst=HArray__operator_index(ap,3);
 adhoc__boxFloat(tp,d.b);
 if(dst!=tp) { newval=tp->p; if(newval) RefCounter__retain(newval); if(dst->p) RefCounter__release(dst->p); dst->p=newval; }
 HFloat__dtor(tp,2);
 dst=HArray__operator_index(ap,4);
 adhoc__boxFloat(tp,count>0 ? float(d.x[0]) : 0.0f);
 if(dst!=tp) { newval=tp->p; if(newval) RefCounter__retain(newval); if(dst->p) RefCounter__release(dst->p); dst->p=newval; }
 HFloat__dtor(tp,2);
 dst=HArray__operator_index(ap,5);
 adhoc__boxFloat(tp,float(d.end));
 if(dst!=tp) { newval=tp->p; if(newval) RefCounter__retain(newval); if(dst->p) RefCounter__release(dst->p); dst->p=newval; }
 HFloat__dtor(tp,2);
 if(ret!=ap) { newval=ap->p; if(newval) RefCounter__retain(newval); if(ret->p) RefCounter__release(ret->p); ret->p=newval; }
 hArrayHandle__destroy(ap,2);
}
