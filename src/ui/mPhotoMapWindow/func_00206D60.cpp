/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" int ui__readWordAt0xA4_00206860(void *) throw();
extern "C" int ui__readWordAt0x5C_0025C2F8(void *);
extern "C" int func_00206D60(void *self,void *target) {
 int i=0;
 void *p=(void *)ui__readWordAt0xA4_00206860(self);
 while(p) {
  if(p==target) return i;
  ++i;
  p=(void *)ui__readWordAt0x5C_0025C2F8(p);
 }
 return -1;
}
