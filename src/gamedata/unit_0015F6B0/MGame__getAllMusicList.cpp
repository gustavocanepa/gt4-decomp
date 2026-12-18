/* compiler: ee-gcc2.96-no-strict-aliasing */
struct H { void *p; char pad[12]; };
struct Rep { int len,cap,ref,sel; };
struct Str { char *p; char pad[12]; };
struct Heap { const char *name; };
struct Ctx { char pad[76]; void *vt; };
struct Entry { short delta,idx; int (*fn)(void *); };
extern Rep D_00659FA8;
extern "C" void hStringHandle__destroy(void *,int);
extern "C" void hString__allocateHandle(void *,void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void adhoc__deallocateAligned(void *,int,int,const char *);
extern "C" Heap *typeInfo__Char();
extern "C" char *func_005C2560(Rep *);
extern "C" Str *func_005C2630(Str *,unsigned,unsigned,const char *,unsigned);
extern "C" int func_0057F260(const char *) throw();
static inline void assign(H *d,H *s) {
 if(d!=s) { void *v=s->p; if(v)RefCounter__retain(v); if(d->p)RefCounter__release(d->p); d->p=v; }
}
static inline void init(Str *s,const char *text) {
 Rep *r=&D_00659FA8; char *q;
 if(r->sel) q=func_005C2560(r); else { q=(char *)(r+1); r->ref=r->ref+1; }
 s->p=q;
 func_005C2630(s,0,-1,text,func_0057F260(text));
}
static inline void release(Str *s) {
 Rep *r=(Rep *)(s->p-16); if(--r->ref==0) { int n=r->cap+16; adhoc__deallocateAligned(r,n,4,typeInfo__Char()->name); }
}
extern "C" void hArray__allocateHandle_002EFBF0(H *);
extern "C" int func_00460BF0();
extern "C" int func_00460C18(int,const char **,const char **,const char **);
extern "C" void func_002EEEB0(H *,void *,H *);
extern "C" void RefHandle__destroy_00309378(H *,int);
extern "C" void hStringHandle__initRetained(H *,int *);
extern "C" void adhoc__boxInt(H *,int);
extern "C" void HInt__dtor(H *,int);
extern "C" void hArrayHandle__destroy(H *,int);
extern "C" void MGame__getAllMusicList(H *out) {
 H list;
 const char *name,*maker,*country;
 H row;
 H res;
 H value;
 Str s1;
 H null1;
 H value2;
 Str s2;
 H null2;
 H value3;
 Str s3;
 int z1,z2,z3;
 hArray__allocateHandle_002EFBF0(&list);
 int i=0;
 int count=func_00460BF0();
 for(;i<count;i++) {
  name=0; maker=0; country=0;
  if(func_00460C18(i,&name,&maker,&country)) {
   H *r=&row; hArray__allocateHandle_002EFBF0(r);
   if(name) {
    H *pr=&res; void *p=r->p; Str *s=&s1; init(s,name);
    hString__allocateHandle(&value,s); func_002EEEB0(pr,p,&value); RefHandle__destroy_00309378(pr,2); hStringHandle__destroy(&value,2); release(s);
   } else {
    H *pr=&res; void *p=r->p; z1=0; hStringHandle__initRetained(&null1,&z1); func_002EEEB0(pr,p,&null1); RefHandle__destroy_00309378(pr,2); hStringHandle__destroy(&null1,2);
   }
   if(maker) {
    H *pr=&res; void *p=r->p; Str *s=&s2; init(s,maker);
    hString__allocateHandle(&value2,s); func_002EEEB0(pr,p,&value2); RefHandle__destroy_00309378(pr,2); hStringHandle__destroy(&value2,2); release(s);
   } else {
    H *pr=&res; void *p=r->p; z2=0; hStringHandle__initRetained(&null2,&z2); func_002EEEB0(pr,p,&null2); RefHandle__destroy_00309378(pr,2); hStringHandle__destroy(&null2,2);
   }
   if(country) {
    H *pr=&res; void *p=r->p; Str *s=&s3; init(s,country);
    hString__allocateHandle(&value3,s); func_002EEEB0(pr,p,&value3); RefHandle__destroy_00309378(pr,2); hStringHandle__destroy(&value3,2); release(s);
   } else {
    H *pr=&res; void *p=r->p; z3=0; hStringHandle__initRetained(&value,&z3); func_002EEEB0(pr,p,&value); RefHandle__destroy_00309378(pr,2); hStringHandle__destroy(&value,2);
   }
   H *pr=&res; void *p=r->p; adhoc__boxInt(&value,i); func_002EEEB0(pr,p,&value); RefHandle__destroy_00309378(&res,2); HInt__dtor(&value,2);
   func_002EEEB0(&res,list.p,r); RefHandle__destroy_00309378(&res,2); hArrayHandle__destroy(r,2);
  }
 }
 assign(out,&list); hArrayHandle__destroy(&list,2);
}
