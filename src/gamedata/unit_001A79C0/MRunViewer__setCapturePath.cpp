#include "types.h"
struct Rep{int len,cap,ref,sel;};
struct Str{char*p;};
struct Ref{int p;char pad[12];};
struct Owner{char pad[0x10];char*p;};
extern char D_00692C08[];
extern "C" void mRunViewer__initHandleFromCast(void*);
extern "C" void mRunViewerHandle__destroy(void*,int);
extern "C" void hString__initHandleFromCast(void*,void*);
extern "C" void hStringHandle__destroy(void*,int);
extern "C" Str*adhoc__add0x10ToInput_00314920(int);
extern "C" void*func_005A6AB0(void*,const char*,unsigned int);
static inline const char*c_str(Str*s){
 int len=((Rep*)s->p)[-1].len;
 if(len==0)return D_00692C08;
 s->p[len]=0;
 return s->p;
}
extern "C" void MRunViewer__setCapturePath(void*,void*,int count,void*args){
 int h[4];int buf[4];int*ps;char*dst;
 if(count>0){
 mRunViewer__initHandleFromCast(h);
 ps=buf;
 hString__initHandleFromCast(ps,args);
 dst=((Owner*)h[0])->p;
 func_005A6AB0(dst+0x25C,c_str(adhoc__add0x10ToInput_00314920(*ps)),0x7F);
 hStringHandle__destroy(ps,2);
 mRunViewerHandle__destroy(h,2);
 }
}
