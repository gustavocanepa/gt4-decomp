extern "C" char D_008468E8[];
extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);
extern "C" int func_004616E8(void *,int,float,int);
extern "C" void func_00461808(void *s,int a,float f,int b) { acquireLock(D_008468E8);func_004616E8(s,a,f,b);releaseLock(D_008468E8); }
