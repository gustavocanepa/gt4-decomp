/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Base { char pad[0xA8]; virtual ~Base(); };
struct Elem : Base {
 char tail[0x44];
 Elem() __asm__("func_004AF598");
 virtual ~Elem();
};
struct Holder { Elem a[128]; };
extern Holder D_0062A078;
inline void *operator new(unsigned int,void *p) { return p; }
extern "C" void unitStatics_004AC920__dispatch(int initialize,int priority) {
 if(priority==0xFFFF) {
  if(initialize==1) new (&D_0062A078) Holder;
 }
 if(priority==0xFFFF && initialize==0) D_0062A078.~Holder();
}
