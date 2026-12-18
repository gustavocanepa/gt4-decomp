/* compiler: ee-gcc2.96-no-strict-aliasing */
struct H { void *p; char pad[12]; };
struct Str {char *p; char pad[12];};
struct Rep {int len,cap,ref,sel;};
struct TI {const char *name;};
extern Rep D_00659FA8;
extern char D_0068EEA8[];
extern "C" {
void mCarGarage__initHandleFromCast(void *,void *) throw();
void mCarGarageHandle__destroy(void *,int) throw();
void *gamedata__readWordAt0x14_00147D80(void *);
void *race__passWordAt0x490AsSecondArg_00441248(void *);
const char *func_00445370(void *);
void hArray__allocateHandle_002EFBF0(void *);
int func_00448788(void *,int *,int *);
const char *func_00448DF0(int);
int func_0057F238(const char *,const char *) throw();
int func_0057F260(const char *) throw();
char *func_005C2560(Rep *);
void *func_005C2630(Str *,int,int,const char *,int);
void hString__allocateHandle(void *,Str *);
void *func_002EEEB0(void *,void *,void *);
void RefHandle__destroy_00309378(void *,int);
void hStringHandle__destroy(void *,int);
TI *typeInfo__Char();
void adhoc__deallocateAligned(void *,int,int,const char *);
int func_004478F8(void *,int *,int);
void RefCounter__retain(void *);
void RefCounter__release(void *);
void hArrayHandle__destroy(void *,int);
}
static inline void release(Str *s) {
 Rep *r=(Rep*)(s->p-16);
 if(--r->ref==0) {int size=r->cap+16;adhoc__deallocateAligned(r,size,4,typeInfo__Char()->name);}
}
static inline void assign(H *dst,H *src) {
 if(dst!=src) {void *p=src->p; if(p)RefCounter__retain(p); if(dst->p)RefCounter__release(dst->p);dst->p=p;}
}
extern "C" void MCarGarage__get_name(H *out,H *src) {
 struct Frame {H h;H sym;Str a;Str b;} f;
 mCarGarage__initHandleFromCast(&f.h,src);
 const char *text=func_00445370(race__passWordAt0x490AsSecondArg_00441248(gamedata__readWordAt0x14_00147D80(f.h.p)));
 if(text) {
 Rep *r=&D_00659FA8; Str *ps=&f.a; char *d;
 if(r->sel)d=func_005C2560(r);else {d=(char*)(r+1);r->ref++;}
 ps->p=d;
 func_005C2630(ps,0,-1,text,func_0057F260(text));
 H *sym=&f.sym;
 hString__allocateHandle(sym,ps);
 assign(out,sym);hStringHandle__destroy(sym,2);release(ps);
 }else{
 const char *s=D_0068EEA8;
 Rep *r=&D_00659FA8; Str *ps=&f.b;char *d;
 if(r->sel)d=func_005C2560(r);else {d=(char*)(r+1);r->ref++;}
 ps->p=d;
 func_005C2630(ps,0,-1,s,func_0057F260(s));
 H *sym=&f.sym;
 hString__allocateHandle(sym,ps);
 assign(out,sym);hStringHandle__destroy(sym,2);release(ps);
 }
 mCarGarageHandle__destroy(&f.h,2);
}
