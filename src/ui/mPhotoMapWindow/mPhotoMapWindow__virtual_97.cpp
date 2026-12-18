/* compiler: ee-gcc2.96-no-strict-aliasing */
struct E { short delta,index; void (*fn)(void *,int,void *); };
struct S { int x; E *vt; };
extern "C" int func_00208308(S *) throw();
extern "C" int func_0025C418(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void mPhotoMapWindow__virtual_97(S *self,int arg1) {
 void *next=(void *)func_00208308(self);
 while(next) {
   void *p=next;
   next=(void *)func_0025C418(p);
   RefCounter__retain(p);
   E *e=&self->vt[103];
   e->fn((char *)self+e->delta,arg1,p);
   RefCounter__release(p);
 }
}
