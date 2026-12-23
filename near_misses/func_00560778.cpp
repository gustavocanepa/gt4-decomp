/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 5 of 195 instructions differ. Not part of the build.
 * D123: storing D_00873F40.ring before the cache flush of D_00874300 (independent stores: the
 * flushed 0x40 bytes do not overlap D_00873F40) gives 5; flush-then-store, as retail's order
 * suggests, is 7. Retail keeps &D_00874300 in $s1 across func_005AE6D8 and stores ring after
 * it; here the address stays in $v0 and the store fills the jal slot. A named ring local for the
 * three uses is 7; storing version after ring 6. */
/* Binds the IOP sound-stream RPC server (id 0x046D046D), checks its version and creates the
 * request semaphore. Fatal errors hang in a busy-wait, as the SDK samples do. */

/* SIF RPC client record (sceSifClientData, 0x40 bytes); `server` is non-zero once bound. */
struct Client {
    char p0[0x24];
    void *server;
    char p28[0x18];
};

/* Kernel semaphore parameters (struct SemaParam). */
struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

/* Opaque 0x160-byte settings block, copied into the RPC buffer when D_00654A80 is set. */
struct Settings { char data[0x160]; };

/* 0x240-byte RPC send/receive buffer. */
struct RpcBuffer {
    int x0;
    int version;
    char p8[0x54];
    void *ring;
    char p60[0x10];
    Settings settings;
    char p1d0[0x70];
};

extern Client D_00873F00;
extern RpcBuffer D_00873F40;
extern Settings D_00874180;
extern char D_00874300[0x40];
extern int D_00654A80;
extern int *D_00654A84;
extern int D_00654A88;

extern "C" void func_00560770(...) throw();
extern "C" void *func_005A48D8(void *dst, int c, unsigned int n);
extern "C" int func_005ADCA0(SemaParam *param);
extern "C" void func_005AE6D8(unsigned int start, unsigned int end);
extern "C" void func_005B1028(int mode);
extern "C" int func_005B17D0(Client *client, unsigned int server_id, int mode);
extern "C" int func_005B19B0(Client *cl, int rpc, unsigned int mode, void *send, int ssize, void *recv,
                             int rsize, void *endfunc, void *edata);

static inline void ee_nop(void) { asm volatile("nop"); }

/* SDK nopdelay(): a short busy delay. */
static inline void nop_delay(void)
{
    ee_nop();
    ee_nop();
    ee_nop();
    ee_nop();
    ee_nop();
}

/* Unrecoverable error: spin forever. */
static inline void hang(void)
{
    while (1)
        nop_delay();
}

extern "C" int func_00560778(void)
{
    SemaParam sema;
    int i;
    int version;

    func_005B1028(0);
    D_00654A84 = (int *)((unsigned int)D_00874300 | 0x20000000);
    *D_00654A84 = 0;

    while (1) {
        i = 0x10000;
        if (func_005B17D0(&D_00873F00, 0x046D046D, 0) < 0)
            hang();
        if (D_00873F00.server != 0)
            break;
        /* Server not registered yet: wait a little and retry. */
        do {
            i--;
            nop_delay();
        } while (i != -1);
    }

    D_00873F40.version = 0;
    D_00873F40.ring = D_00874300;
    func_005AE6D8((unsigned int)D_00874300, (unsigned int)D_00874300 + 0x3f);
    if (func_005B19B0(&D_00873F00, 0xc, 0, &D_00873F40, 0x240, &D_00873F40, 0x240, 0, 0) != 0)
        hang();

    version = D_00873F40.version;
    if (version != 0x010b2400) {
        if ((version & 0xffff0000) != 0x010b0000) {
            func_00560770();
            hang();
        }
        func_00560770(D_00873F40.version);
    }

    if (D_00654A88 == -1) {
        SemaParam *p = &sema;
        func_005A48D8(p, 0, sizeof(sema));
        p->initCount = 1;
        p->maxCount = 1;
        p->option = 0;
        D_00654A88 = func_005ADCA0(p);
        if (D_00654A88 == -1)
            hang();
    }

    if (D_00654A80) {
        D_00873F40.settings = D_00874180;
        func_005B19B0(&D_00873F00, 0x12, 0, &D_00873F40, 0x240, &D_00873F40, 0x240, 0, 0);
        D_00654A80 = 0;
    }
    return 0;
}
