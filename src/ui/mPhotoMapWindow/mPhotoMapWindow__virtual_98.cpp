/* compiler: ee-gcc2.96-no-strict-aliasing */
struct E { short delta,index; void (*fn)(void *,int,void *); };
struct S { int x; E *vt; };
extern "C" int ui__readWordAt0xA4_00206868(S *) throw();
extern "C" int ui__readWordAt0x5C_0025C300(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void mPhotoMapWindow__virtual_98(S *self,int arg1) {
 void *next=(void *)ui__readWordAt0xA4_00206868(self);
 while(next) {
   void *p=next;
   next=(void *)ui__readWordAt0x5C_0025C300(p);
   RefCounter__retain(p);
   E *e=&self->vt[103];
   e->fn((char *)self+e->delta,arg1,p);
   RefCounter__release(p);
 }
}
