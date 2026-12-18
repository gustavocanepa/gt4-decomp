extern "C" char D_00846918[];
extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);
extern "C" int func_00461C28(void *,int,float,int);
extern "C" void func_00462188(void *s,int a,float f,int b) { acquireLock(D_00846918);func_00461C28(s,a,f,b);releaseLock(D_00846918); }
