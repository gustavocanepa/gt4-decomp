extern char D_00698C18[];
extern "C" void* adhoc__allocateAligned(int,int,void*);
extern "C" void mScriptEvent__structor_0(void*,int,int,int,int);
extern "C" void mEventHandle__initRetained(void*,void**);
extern "C" void func_0023A538(void* self,int a,int b,int c,int d) {
 void* p=adhoc__allocateAligned(40,4,D_00698C18);
 mScriptEvent__structor_0(p,a,b,c,d);
 void* q=p;
 mEventHandle__initRetained(self,&q);
}
