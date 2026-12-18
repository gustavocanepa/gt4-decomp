/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;
struct Rep { int len,cap,ref,sel; };
struct Str { char *p; char pad[12]; };
struct Type { const char *name; };
struct Entry { short delta,index; int (*fn)(void *); };
struct Obj { int x; Entry *vt; };
struct Block { long data[152]; };
extern Rep D_00659FA8;
extern char D_006614F8[];
extern "C" void mGarage__initHandleFromCast(void *,void *) throw();
extern "C" void mGarageHandle__destroy(void *,int) throw();
extern "C" void mCarGarage__initHandleFromCast(void *,void *);
extern "C" char *gamedata__readWordAt0x14_00147D80(void *);
extern "C" void mCarGarageHandle__destroy(void *,int);
extern "C" int func_00435568(void *,int,void *);
extern "C" void func_0017CA80(void *,int,void *);
extern "C" void mMemoryCardManager__initHandleFromCast(void *,void *);
extern "C" void mMemoryCardManagerHandle__destroy(void *,int);
extern "C" void func_001CDA10(void *);
extern "C" int func_001CC528(void *,void *);
extern "C" int func_001CEEC0(void *,void *,void *,void *,int);
extern "C" void media__resetVptrAndDeleteIfOwned_001CC060(void *,int);
extern "C" const char *GT4MC__getFileResultString(int);
extern "C" char *func_005C2560(Rep *);
extern "C" int func_0057F260(const char *) throw();
extern "C" void *func_005C2630(void *,u32,u32,const char *,u32);
extern "C" void hString__allocateHandle(void *,void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void hStringHandle__destroy(void *,int);
extern "C" Type *typeInfo__Char();
extern "C" void adhoc__deallocateAligned(void *,int,int,const char *);
static inline void release(Str *s) {
 Rep *q=(Rep *)(s->p-16);
 if (--q->ref==0) { int size=q->cap+16; adhoc__deallocateAligned(q,size,4,typeInfo__Char()->name); }
}
extern "C" void MGarage__popGarageCar(void **out,void *arg1,int argc,void **args) {
 struct Stack { void *h[4]; int saved[8]; Str str; char ctx[0x4c]; void *vt; } sp;
 mGarage__initHandleFromCast(sp.h,arg1);
 char *garage=*(char **)((char *)sp.h[0]+16);
 mGarageHandle__destroy(sp.h,2);
 if (argc>=2) {
 Obj *o=(Obj *)args[0]; Entry *e=o->vt+11;
 int id=e->fn((char *)o+e->delta);
 mCarGarage__initHandleFromCast(sp.h,args+1);
 char *car=gamedata__readWordAt0x14_00147D80(sp.h[0]);
 mCarGarageHandle__destroy(sp.h,2);
 int result;
 if(id==*(int *)(garage+0x81c8)) {
 result=0;
 sp.saved[0]=*(int *)car;
 *(Block *)car=*(Block *)(garage+0x7d08);
 *(int *)car=sp.saved[0];
 } else if(func_00435568(garage,id,car)!=0) result=0;
 else {
 int made=0; void *a;
 if(argc>=3) a=args+2;
 else { func_0017CA80(&sp.str,0x11,0); a=&sp.str; made=1; }
 mMemoryCardManager__initHandleFromCast(sp.h,a);
 if(made) mMemoryCardManagerHandle__destroy(&sp.str,2);
 result=3;
 func_001CDA10(sp.ctx);
 if(func_001CC528(sp.ctx,*(void **)((char *)sp.h[0]+0x1c)))
 result=func_001CEEC0(sp.ctx,*(void **)((char *)sp.h[0]+0x1c),garage,car,id);
 sp.vt=D_006614F8;
 media__resetVptrAndDeleteIfOwned_001CC060(sp.ctx,0);
 mMemoryCardManagerHandle__destroy(sp.h,2);
 }
 const char *text=GT4MC__getFileResultString(result);
 Str *s=&sp.str;
 Rep *r=&D_00659FA8; char *d;
 if(r->sel) d=func_005C2560(r);
 else {d=(char *)(r+1); r->ref++;}
 s->p=d;
 func_005C2630(s,0,-1,text,func_0057F260(text));
 hString__allocateHandle(sp.h,s);
 if(out!=sp.h) { void *v=sp.h[0]; if(v) RefCounter__retain(v); void *old=*out; if(old) RefCounter__release(old); *out=v; }
 hStringHandle__destroy(sp.h,2);
 release(s);
 }
}
