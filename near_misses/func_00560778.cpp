/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 86 of 193 instructions differ (local isolated check). Not part of the build.
 * Uses the existing empty stub signature; original argument contract remains unresolved. */
/* Client init for the IOP RPC server 0x046D046D (0x046D is Logitech's USB vendor id).
 * Binds the server, retrying until the IOP side is up, publishes an uncached notification
 * word and passes its address to the IOP (call 0xC), then checks the IOP module version:
 * 0x010B2400 is expected, another 0x010Bxxxx only warns, anything else halts. Creates the
 * client semaphore on first use and, if a saved configuration is pending, sends it back
 * to the IOP (call 0x12). Returns 0. */
struct SifClientData { char pad[0x24]; void *serve; };
struct SemaParam { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; };
struct Config { char b[0x160]; };
struct RpcBuffer {
    int result;
    int arg;
    int pad0[21];
    int *notify;
    int pad1[4];
    Config config;
    char pad2[0x70];
};

extern SifClientData D_00873F00;
extern RpcBuffer D_00873F40;
extern Config D_00874180;
extern int D_00874300[16];
extern int *D_00654A84;
extern int D_00654A88;
extern int D_00654A80;

extern "C" void func_005B1028(int);
extern "C" int func_005B17D0(void *cd, int id, int mode);
extern "C" int func_005B19B0(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *end, void *param);
extern "C" void func_005AE6D8(void *start, void *end);
extern "C" int func_005ADCA0(SemaParam *);
/* The matched adjacent stub is empty; its original argument contract remains uncertain. */
extern "C" void func_00560770(void);
extern "C" void *memset(void *, int, unsigned int);

extern "C" int func_00560778(void) {
    func_005B1028(0);
    D_00654A84 = (int *)((unsigned int)D_00874300 | 0x20000000);
    *D_00654A84 = 0;
    for (;;) {
        int i = 0x10000;
        if (func_005B17D0(&D_00873F00, 0x046D046D, 0) < 0)
            while (1) ;
        if (D_00873F00.serve != 0)
            break;
        while (i-- != 0) ;
    }
    D_00873F40.arg = 0;
    func_005AE6D8(D_00874300, (char *)D_00874300 + sizeof(D_00874300) - 1);
    D_00873F40.notify = D_00874300;
    if (func_005B19B0(&D_00873F00, 0xC, 0, &D_00873F40, sizeof(RpcBuffer), &D_00873F40, sizeof(RpcBuffer), 0, 0) != 0)
        while (1) ;
    if (D_00873F40.arg != 0x010B2400) {
        if ((D_00873F40.arg & 0xFFFF0000) != 0x010B0000) {
            func_00560770();
            while (1) ;
        }
        func_00560770();
    }
    if (D_00654A88 == -1) {
        SemaParam sp;
        memset(&sp, 0, sizeof(sp));
        sp.initCount = 1;
        sp.maxCount = 1;
        if ((D_00654A88 = func_005ADCA0(&sp)) == -1)
            while (1) ;
    }
    if (D_00654A80) {
        D_00873F40.config = D_00874180;
        func_005B19B0(&D_00873F00, 0x12, 0, &D_00873F40, sizeof(RpcBuffer), &D_00873F40, sizeof(RpcBuffer), 0, 0);
        D_00654A80 = 0;
    }
    return 0;
}
