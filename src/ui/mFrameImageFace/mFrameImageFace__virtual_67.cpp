/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Rep { int len,cap,ref,sel; };
struct Holder { void *p; char pad[12]; };
struct VEntry { short delta,index; int (*fn)(void *); };
struct VObj { int x; char *vt; };
struct Str { char *p; };
struct Handle { VObj *p; };
struct Self { char pad[0xf0]; Str str[8]; Handle h[8]; };
extern "C" void RefHandle__destroy_00210710(void *,int);
extern "C" void ui__adjustArg1By0x30ToRefHandle_copyRetained(void *,void *);
extern "C" void mWindowContextHandle__destroy(void *,int);
extern "C" void func_0026A990(void *,void *,void *,int,int,int);
extern "C" void mImageFace__virtual_67(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
static inline int vc58(VObj *o) {
    VEntry *e=(VEntry *)(o->vt+0x58);
    return e->fn((char *)o+e->delta);
}
static inline void assign(Handle *d, Holder *s) {
    if((void *)d != (void *)s) {
        VObj *v=(VObj *)s->p;
        if(v) RefCounter__retain(v);
        if(d->p) RefCounter__release(d->p);
        d->p=v;
    }
}
static inline bool empty(Str *s) { return ((Rep *)s->p)[-1].len == 0; }
#define LOAD(i,k) { \
    Str *np=&self->str[i]; \
    if(!empty(np)) { \
        Handle *d=&self->h[i]; \
        if(d->p==0 || vc58(d->p)==0) { \
            Holder *ph=&h[k]; \
            ui__adjustArg1By0x30ToRefHandle_copyRetained(ph,self); \
            func_0026A990(&tmp,ph->p,np,1,0,1); \
            assign(d,&tmp); \
            RefHandle__destroy_00210710(&tmp,2); \
            mWindowContextHandle__destroy(ph,2); \
        } \
    } \
}
extern "C" void mFrameImageFace__virtual_67(Self *self) {
    Holder tmp;
    Holder h[7];
    mImageFace__virtual_67(self);
    LOAD(0,0)
    LOAD(1,1)
    LOAD(2,2)
    LOAD(3,3)
    LOAD(4,4)
    LOAD(5,5)
    LOAD(6,6)
    LOAD(7,0)
}
