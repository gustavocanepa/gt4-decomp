/* compiler: ee-gcc2.96-stl */
#include <stl_algobase.h>
#include <stl_alloc.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
#include <stl_vector.h>
#include <stl_function.h>
#include <stl_numeric.h>
#include <stl_tempbuf.h>
#include <stl_heap.h>
#include <stl_algo.h>
struct G { char pad[0x39DF8]; int v0,v1; }; extern G *D_00622F4C;
struct Self { char pad[0x64]; int idx,seed; };
extern char D_006614F8[], D_00661A70[], D_00660CD8[];
extern "C" void func_001D16E0(void *,int);
extern "C" void *func_001CBFE0(void *);
extern "C" void func_001CC060(void *,int);
extern "C" int func_001D1228(void *,int);
extern "C" int func_001D1038(void *,void *,int,int);
extern "C" int func_001D1340(void *,int,void *);
extern "C" void free(void *) throw();
extern "C" void *func_00575E60(int align, unsigned size);
extern "C" void func_00579420(void *,int);
extern "C" float func_00579548(void *);

template <class T>
class GameAlloc {
public:
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef T value_type;
    template <class U> struct rebind { typedef GameAlloc<U> other; };
    GameAlloc() throw() {}
    GameAlloc(const GameAlloc &) throw() {}
    template <class U> GameAlloc(const GameAlloc<U> &) throw() {}
    ~GameAlloc() throw() {}
    T *allocate(size_type n, const void * = 0) {
        return n != 0 ? (T *)func_00575E60(0x10, n * sizeof(T)) : 0;
    }
    void deallocate(T *p, size_type n) { free(p); }
    size_type max_size() const throw() { return size_t(-1) / sizeof(T); }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};

/* random number functor for random_shuffle over the race's random generator */
struct RandGen {
    void *state;
    RandGen(void *s) : state(s) {}
    int operator()(int n) { return (int)(func_00579548(state) * n); }
};
struct Context { char *vt; char pad[12]; char table[0xC80]; int count; char tail[12]; ~Context(){vt=D_00660CD8;} };
struct Reader { char pad[0x4c]; char *vt; void *p; char tail[12]; };
struct Rng {char data[0x9d0];};
extern "C" int func_004349A8(Self *self,void *out) {
 Context ctx;
 char *basevt=D_006614F8;

 func_001D16E0(&ctx,D_00622F4C->v0);
 char *table=ctx.table;
 ctx.count=0;
 Reader reader;
 Reader *r=&reader;
 func_001CBFE0(r);
 r->vt=D_00661A70; r->p=0;
 func_001D1228(r,0);
 r->p=table;
 int err=func_001D1038(r,&ctx,0,0);
 int count=ctx.count;
 if(err) { reader.vt=basevt;func_001CC060(r,0);return 0; }
 if(!count) {reader.vt=basevt;func_001CC060(r,0);return 0;}
 if(self->idx>=ctx.count) self->idx=0;
 int i=self->idx++;
 if(D_00622F4C->v1==1) {
  Rng rng;
  func_00579420(&rng,self->seed);
  vector<int, GameAlloc<int> > order(ctx.count);
  iota(order.begin(),order.end(),0);
  RandGen gen(&rng);
  random_shuffle(order.begin(),order.end(),gen);
  i=order[i];
 }
 int ok=func_001D1340(table,i,out);
 int result=ctx.count;
 reader.vt=D_006614F8;
 if(!ok) result=0;
 func_001CC060(r,0);
 return result;
}
