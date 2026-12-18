/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Heap { const char *name; };
extern "C" Heap *typeInfo__Char();
extern "C" void adhoc__deallocateAligned(void *, unsigned, int, const char *);
struct Rep { unsigned len, cap, ref; bool selfish;
 static void operator delete(void *p, unsigned n) { adhoc__deallocateAligned(p, n, 4, typeInfo__Char()->name); }
 void release() { if (--ref == 0) operator delete(this, sizeof(Rep) + cap); }
 char *data() { return (char *)(this + 1); }
 char &operator[](unsigned s) { return data()[s]; }
};
struct Str;
extern "C" Str *func_005CB5A0(void *, unsigned, int);
struct Str { char *p; char pad[12];
 Rep *rep() const { return (Rep *)p - 1; }
 unsigned length() const { return rep()->len; }
 void unique() { if (rep()->ref > 1) func_005CB5A0(this, length(), 1); }
 void selfish() { unique(); rep()->selfish = true; }
 char &operator[](unsigned pos) { selfish(); return (*rep())[pos]; }
};
struct Handle { int p; char pad[12]; int get() const { return p; } };
struct Obj { int ref; char *vt; };
struct Items { char pad[20]; int *list; char pad2[8]; int count; };
struct Owner { char pad[44]; Items *items; };
struct VE { short delta,index; int (*fn)(void *, int); };
struct SE { short delta,index; void (*fn)(Str *, void *); };
extern "C" void RefHandle__copyRetained_00309360(void *, void *);
extern "C" void RefHandle__destroy_00309378(void *, int);
extern "C" void func_002ECDE0(void *);
extern "C" void func_002EC260(void *, int, void *);
extern "C" void RefHandle__initEmpty_00306E80(void *);
extern "C" void adhoc__adjustArg1By0x38ToRefHandle_copyRetained(void *, int);
extern "C" void func_003069F8(int, void *, void *);
extern "C" void hModuleHandle__destroy(void *, int);
extern "C" void hArray__allocateHandle_002EFBF0(void *);
extern "C" int func_005DB110(const char *, ...);
extern "C" int hArray__size(void *);
extern "C" void hArrayHandle__destroy(void *, int);
extern "C" int adhoc__readWordAt0x20_00322060(void *);
extern "C" void func_00305DF8(int, void *, void *);
extern "C" void RefHandle__destroy_002EA590(void *, int);
extern char HSymbol__System_00322068[], HSymbol__LOAD_PATH_00322068[], HSymbol__OP_MUL_00322068[], D_0069E448[], D_0069E450[], D_0069E428[];
static inline void stringify(Str *s, Obj *o) {
 SE *e = (SE *)(o->vt + 0x18);
 e->fn(s, (char *)o + e->delta);
}
static inline const char *cstr(Str *s) {
 if (((Rep *)s->p - 1)->len == 0) return D_0069E428;
 s->p[((Rep *)s->p - 1)->len] = 0;
 return s->p;
}
static inline void release(Str *s) { ((Rep *)s->p - 1)->release(); }
extern "C" void mRequire__execute(void *unused, Owner *owner) {
 int h[4]; Str s; int ctx[4], result[4]; Handle work, list;
 unsigned i = 0;
 Items *it = owner->items;
 int idx = it->count - 1;
 it->count = idx;
 RefHandle__copyRetained_00309360(h, it->list + idx);
 stringify(&s, (Obj *)h[0]);
 for (; i < s.length(); i++) {
  if (s[i] == '\\') s[i] = '/';
 }
 func_002ECDE0(ctx);
 func_002EC260(result, ctx[0], &s);
 if (!result[0]) {
  int n = 0;
  RefHandle__initEmpty_00306E80(&work);
  adhoc__adjustArg1By0x38ToRefHandle_copyRetained(&list, ctx[0]);
  func_003069F8(list.get(), &work, HSymbol__System_00322068);
  hModuleHandle__destroy(&list, 2);
  hArray__allocateHandle_002EFBF0(&list);
  func_003069F8(work.get(), &list, HSymbol__LOAD_PATH_00322068);
  func_005DB110(D_0069E448);
  int count = hArray__size((void *)list.get());
  for (; n < count;) {
   Str tmp;
   Obj *o = (Obj *)list.get();
   VE *e = (VE *)(o->vt + 0x70);
   int index = n++;
   Obj **p = (Obj **)e->fn((char *)o + e->delta, index);
   stringify(&tmp, *p);
   func_005DB110(D_0069E450, cstr(&tmp));
   release(&tmp);
  }
  hArrayHandle__destroy(&list, 2);
  hModuleHandle__destroy(&work, 2);
 }
 func_00305DF8(adhoc__readWordAt0x20_00322060(owner), result, HSymbol__OP_MUL_00322068);
 hModuleHandle__destroy(result, 2);
 RefHandle__destroy_002EA590(ctx, 2);
 release(&s);
 RefHandle__destroy_00309378(h, 2);
}
