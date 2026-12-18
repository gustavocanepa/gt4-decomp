struct S {char pad[18];unsigned short count;};
extern "C" int func_004AA788(S *);
extern "C" int pgluCacheGetSize(unsigned,S *);
extern "C" void pgluRelocateTexSet(S *,int);
extern "C" void func_00499508(S *);
extern "C" void func_004A2038(int);
extern "C" void func_004A4910();
extern "C" int pgluCacheTexSetPath3(S *self){if(!self->count)return -1;int n=func_004AA788(self);if(n<0){n=pgluCacheGetSize(self->count<<6,self);if(n>=0){pgluRelocateTexSet(self,n);func_00499508(self);func_004A2038(1);func_004A4910();}}return n;}
