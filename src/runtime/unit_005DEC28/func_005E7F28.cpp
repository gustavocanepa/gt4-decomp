/* compiler: ee-gcc2.96-stl */
#include <stl_algobase.h>
#include <stl_alloc.h>
#include <stl_construct.h>
#include <stl_uninitialized.h>
extern "C" void RefHandle__copyRetained_002B5E58(void *, const void *);
extern "C" void RefHandle__destroy_002B5E70(void *, int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void *MListItem__tf() throw();
extern "C" void *adhoc__allocateAligned(unsigned int, int, const char *);
extern "C" void adhoc__deallocateAligned(void *, int, int, const char *);
struct HObject {
 void *p;
 HObject(const HObject &o) {RefHandle__copyRetained_002B5E58(this, &o);}
 ~HObject() {RefHandle__destroy_002B5E70(this, 2);}
 HObject &operator=(const HObject &o) {
  if (this != &o) { void *v=o.p; if(v)RefCounter__retain(v); void *old=p; if(old)RefCounter__release(old); p=v; } return *this;
 }
};
template<> HObject *__uninitialized_copy_aux(HObject *,HObject *,HObject *,__false_type) __asm__("func_005E8288");
template<> HObject *__uninitialized_fill_n_aux(HObject *,unsigned int,const HObject &,__false_type) throw() __asm__("func_005E82E8");
template<> void fill(HObject *,HObject *,const HObject &) __asm__("func_005E8200");
static inline const unsigned int &maxn(const unsigned int &a, const unsigned int &b) {return a < b ? b : a;}
struct Vec {
 int alloc; HObject *start,*finish,*end;
 unsigned int size() const {return finish-start;}
 HObject *allocate(unsigned int n) {return (HObject *)adhoc__allocateAligned(n*4,4,*(const char **)MListItem__tf());}
 void deallocate(HObject *p,unsigned int n) {if(p)adhoc__deallocateAligned(p,n*4,4,*(const char **)MListItem__tf());}
};
extern "C" void func_005E7F28(Vec *v,HObject *position,unsigned int n,const HObject &x) {
 if(n!=0) {
  if((unsigned int)(v->end-v->finish)>=n) {
   HObject x_copy=x;
   const unsigned int elems_after=v->finish-position;
   HObject *old_finish=v->finish;
   if(elems_after>n) {
    uninitialized_copy(v->finish-n,v->finish,v->finish);
    v->finish+=n;
    copy_backward(position,old_finish-n,old_finish);
    fill(position,position+n,x_copy);
   } else {
    uninitialized_fill_n(v->finish,n-elems_after,x_copy);
    v->finish+=n-elems_after;
    uninitialized_copy(position,old_finish,v->finish);
    v->finish+=elems_after;
    fill(position,old_finish,x_copy);
   }
  } else {
   const unsigned int old_size=v->size();
   const unsigned int len=old_size+maxn(old_size,n);
   HObject *new_start=v->allocate(len);
   HObject *new_finish=new_start;
   new_finish=uninitialized_copy(v->start,position,new_start);
   new_finish=uninitialized_fill_n(new_finish,n,x);
   new_finish=uninitialized_copy(position,v->finish,new_finish);
   destroy(v->start,v->finish);
   v->deallocate(v->start,v->end-v->start);
   v->start=new_start; v->finish=new_finish; v->end=new_start+len;
  }
 }
}
