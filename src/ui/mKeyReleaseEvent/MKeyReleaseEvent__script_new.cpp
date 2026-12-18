/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Obj { int head; void *vt; char pad[0x18]; int a,b; float x,y; };
extern char D_0069BC80[],mKeyReleaseEvent__vtable[];
extern "C" void *adhoc__allocateAligned(unsigned int,int,const char *);
extern "C" void mWindowEvent__construct(Obj *,int,int);
extern "C" void mKeyEventHandle__initRetained(void *,Obj **);
extern "C" void mKeyReleaseEventHandle__destroy(void *,int) throw();
extern "C" void RefCounter__retain(int);
extern "C" void RefCounter__release(int);
extern "C" void MKeyReleaseEvent__script_new(int *dst) {
    float zero = 0.0f;
    int buf[4];
    Obj *tmp;
    Obj **pt = &tmp;
    Obj *p = (Obj *)adhoc__allocateAligned(0x30,4,D_0069BC80);
    mWindowEvent__construct(p,0,0);
    p->a = 0;
    p->b = 0;
    p->x = zero;
    p->vt = mKeyReleaseEvent__vtable;
    p->y = zero;
    tmp = p;
    mKeyEventHandle__initRetained(buf,pt);
    if (dst != buf) {
        int n = buf[0];
        if (n) RefCounter__retain(n);
        int old = *dst;
        if (old) RefCounter__release(old);
        *dst = n;
    }
    mKeyReleaseEventHandle__destroy(buf,2);
}
