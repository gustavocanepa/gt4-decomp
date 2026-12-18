/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Base { char pad[0x1C]; virtual ~Base(); };
struct Mic : Base {
 char tail[0xC];
 Mic() __asm__("func_0039A6F8");
 virtual ~Mic();
};
struct Holder { Mic a[3]; };
extern Holder D_00621350;
inline void *operator new(unsigned int,void *p) { return p; }
extern "C" void unitStatics_003935E0__dispatch(int initialize,int priority) {
 if(priority==0xFFFF) {
  if(initialize==1) new (&D_00621350) Holder;
 }
 if(priority==0xFFFF && initialize==0) D_00621350.~Holder();
}
