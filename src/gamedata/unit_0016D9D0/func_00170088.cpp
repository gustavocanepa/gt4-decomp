/* compiler: ee-gcc2.96-no-strict-aliasing */
struct H { void *p; int pad[3]; };
struct Item { long x; long id; long rest[2]; };
struct G { char pad[16]; Item *items; };
struct It { Item *p; int i; int pad[2]; };
struct Desc { char data[32]; };
extern "C" void mCarGarageHandle__destroy(H *, int);
extern "C" int func_00145B20(void *, const void *, int);
extern "C" void *gamedata__readWordAt0x14_00147D80(void *);
extern "C" void func_00148030(H *);
extern "C" void hArrayHandle__copyRetained(H *, H *);
extern "C" void hArrayHandle__destroy(H *, int);
extern "C" H *func_002EEEB0(H *, void *, H *);
extern "C" H *hArray__allocateHandle_002EFBF0(H *);
extern "C" void RefHandle__destroy_00309378(H *, int);
extern "C" int func_00435630(Item *);
extern "C" int func_00435958(Item *, int);
extern "C" void *race__passWordAt0x490AsSecondArg_00441248(void *);
extern "C" int SPEC_DATABASE__CarEquipments__getDriveTrainType(void *);
extern "C" int func_00445EB0(void *);
extern "C" int func_00448820(long, Desc *);
extern "C" unsigned char race__readU8At0xE(Desc *);
extern "C" unsigned char race__readU8At0x10(Desc *);
static inline void init(It *i, Item *p, int n) { i->p=p; i->i=n; }
static inline int eq(const It *a, const It *b) { int r=0; if (a->p == b->p) r=a->i == b->i; return r; }
static inline int neq(const It *a,const It *b) { return eq(a,b)^1; }
static inline long *value(It *a) { Item *e=a->p+a->i; return &e->id; }
static inline void advance(It *a) { a->i=func_00435958(a->p,a->i); }
extern "C" H *func_00170088(H *ret, G *g, int a, int b, int c) {
 H list;
 It end;
 It cur;
 Desc desc;
 H car;
 H tmp;
 Item *p=g->items;
 func_00435630(p);
 hArray__allocateHandle_002EFBF0(&list);
 init(&end,p,1000);
 init(&cur,p,func_00435958(p,-1));
 for (; neq(&cur,&end); advance(&cur)) {
  Desc *d=&desc;
  func_00448820(*value(&cur),d);
  if (a>=0 && a!=race__readU8At0xE(d)) continue;
  if (b>=0 && b!=race__readU8At0x10(d)) continue;
  H *h=&car;
  func_00148030(h);
  func_00145B20(h->p,value(&cur),cur.i);
  if (c>=0 && (!func_00445EB0(race__passWordAt0x490AsSecondArg_00441248(gamedata__readWordAt0x14_00147D80(h->p))) || SPEC_DATABASE__CarEquipments__getDriveTrainType(race__passWordAt0x490AsSecondArg_00441248(gamedata__readWordAt0x14_00147D80(h->p)))!=c)) {
   mCarGarageHandle__destroy(h,2);
   continue;
  }
  func_002EEEB0(&tmp,list.p,h);
  RefHandle__destroy_00309378(&tmp,2);
  mCarGarageHandle__destroy(h,2);
 }
 hArrayHandle__copyRetained(ret,&list);
 hArrayHandle__destroy(&list,2);
 return ret;
}
