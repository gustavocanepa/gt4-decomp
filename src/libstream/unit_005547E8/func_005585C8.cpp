/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

extern int D_0064D260,D_0064D25C;
extern Thread *D_0064D254,*D_0064D258;
extern void *D_00873560;
extern "C" void *exception__structor_0(unsigned);
extern "C" void func_00557C70(void *,float);
extern "C" int func_005782E8(int,int);
extern "C" void func_00558578(void *);
extern "C" void func_005585A0(void *);
extern "C" void func_00558960(float);
extern "C" void func_005585C8(float f) {
    if(!D_0064D260) {
        void **storage=&D_00873560;
        void *p=exception__structor_0(0x7a0);
        func_00557C70(p,f);
        *storage=p;
        int *sema=&D_0064D25C;
        *sema=func_005782E8(1,1);
        Thread *a=func_00575098(ThreadDescriptor(func_00558578,0),func_00578610(func_00578B50(3,2)));
        D_0064D254=a; func_005788B8(a);
        Thread *b=func_00575098(ThreadDescriptor(func_005585A0,0),func_00578610(func_00578B50(2,0)));
        D_0064D258=b; func_005788B8(b);
        func_00558960(1.0f);
        D_0064D260=1;
    }
}
