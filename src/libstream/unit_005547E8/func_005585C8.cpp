/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Callback { void (*fn)(); int arg; };
extern int D_0064D260,D_0064D25C,D_0064D254,D_0064D258;
extern void *D_00873560;
extern "C" void *exception__structor_0(unsigned);
extern "C" void func_00557C70(void *,float);
extern "C" int func_005782E8(int,int);
extern "C" int func_00578B50(unsigned,int);
extern "C" void *libstream__subtract0x40FromInput(int);
extern "C" int func_00575098(Callback *,void *);
extern "C" void func_005788B8(int);
extern "C" void func_00558578();
extern "C" void func_005585A0();
extern "C" void func_00558960(float);
extern "C" void func_005585C8(float f) {
    Callback cb;
    if(!D_0064D260) {
        void **storage=&D_00873560;
        void *p=exception__structor_0(0x7a0);
        func_00557C70(p,f);
        *storage=p;
        int *sema=&D_0064D25C;
        *sema=func_005782E8(1,1);
        cb.fn=func_00558578; cb.arg=0;
        int a=func_00575098(&cb,libstream__subtract0x40FromInput(func_00578B50(3,2)));
        D_0064D254=a; func_005788B8(a);
        cb.fn=func_005585A0; cb.arg=0;
        int b=func_00575098(&cb,libstream__subtract0x40FromInput(func_00578B50(2,0)));
        D_0064D258=b; func_005788B8(b);
        func_00558960(1.0f);
        D_0064D260=1;
    }
}
