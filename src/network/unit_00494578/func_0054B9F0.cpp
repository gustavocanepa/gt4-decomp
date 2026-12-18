/* compiler: ee-gcc2.96-no-strict-aliasing */
extern char *D_0064C3E4;
extern "C" int func_0054A370(int) throw();
extern "C" int func_0054A8A8(int,int) throw() __attribute__((const));
extern "C" void func_00549858(char *,int,int) throw();
extern "C" int func_00562570(int,int,int,int,int);
extern "C" void acquireLock(char *);
extern "C" void releaseLock(char *);
extern "C" int func_0054B9F0(int id,int a,int b,int c) {
    int status=1;
    acquireLock(D_0064C3E4+0x34);
    if (func_0054A370(id)) {
        int q=id/4;
        int r=id%4;
        status=7;
        int result=func_00562570(q,r,a,b,c);
        if(result>=0) status=0;
        status=func_0054A8A8(status,result);
        int offset=(q*111+r*27)*4;
        func_00549858((char *)(offset+(int)D_0064C3E4)+0x78,result,status);
        *(int *)((char *)(offset+(int)D_0064C3E4)+0xcc)=1;
        *((char *)(offset+(int)D_0064C3E4)+0x78)=0;
    }
    releaseLock(D_0064C3E4+0x34);
    return status;
}
