/* compiler: ee-gcc2.9-991111 */
typedef unsigned int u32;

/* Partial RPC client layout, matching func_005B17D0. */
struct Client {
    char unknown0[0x24];
    void *server;
};

struct FileSlot {
    int fd;
    int flags;
    int unknown08[2];
};

/* The interrupt trampoline at 005B28A8 invokes callback(argument).
 * Its saved global-pointer handling is outside this partial layout. */
struct CallbackState {
    void (*callback)(void *);
    void *argument;
};

extern struct Client D_008899C0;
extern struct FileSlot D_008897C0[32];
extern char D_00889A00[], D_00888F00[], D_00888F40[][0x440];
extern struct CallbackState D_00889A40;
extern int D_0065833C, D_00658340, D_00658348;
extern void *D_00888280[2];
extern char D_008899E8[4];

extern void func_005B1028(int);
extern int func_005B72A8(void), func_005B72F8(void);
extern void func_005B0BB0(u32, void (*)(void *, void *), void *);
extern void func_005B23B8(int *);
extern void func_005B28A8(void *, void *);
extern int func_005B17D0(struct Client *, u32, int);
extern void func_005B20E0(void);
extern int func_005ADCE0(int), func_005ADCC0(int);
extern unsigned int func_005B2258(void *, int, int, void *, int, void *, int,
                                 void (*)(void *), void *, int);

/* Register file-I/O interrupt handlers, bind the IOP server and negotiate
 * the reply buffers before marking the subsystem initialized. */
int func_005B28F0(void)
{
    int interruptsEnabled, delay, version;
    struct FileSlot *slot;
    char *reply;
    struct CallbackState *handlerArg = &D_00889A40;

    func_005B1028(0);
    handlerArg->callback = 0;
    handlerArg->argument = 0;
    interruptsEnabled = func_005B72A8();

    /* The receive handler uses only the first argument of the SDK callback. */
    func_005B0BB0(0x80000011, (void (*)(void *, void *))func_005B23B8,
                  D_00889A00);
    func_005B0BB0(0x80000013, func_005B28A8, handlerArg);
    if (interruptsEnabled)
        func_005B72F8();

    for (;;) {
        if (func_005B17D0(&D_008899C0, 0x80000001, 0) < 0)
            return -22;
        if (D_008899C0.server)
            break;
        /* Retry delay also appears in the matched client at 005B6268. */
        delay = 0x100000;
        do {
            delay = delay - 1;
        } while (delay != -1);
    }

    func_005B20E0();
    func_005ADCE0(D_00658348);
    for (slot = D_008897C0; slot < D_008897C0 + 32; ++slot)
        slot->flags = 0;
    func_005ADCC0(D_00658348);

    D_00888280[0] = D_00888F40[0];
    D_00888280[1] = D_00888F40[1];
    reply = D_00888F00;
    /* Preserve the signed error test in the original RPC caller. */
    if ((int)func_005B2258(&D_008899C0, 0xff, 0, D_00888280, 8,
                          reply, 8, 0, 0, 0) < 0)
        return -65537;

    /* Copy the reply words through the uncached EE alias. The byte copies
     * preserve the SDK's unaligned-access sequence. */
    __builtin_memcpy(D_008899E8, (void *)((u32)reply | 0x20000000), 4);
    __builtin_memcpy(&version, (void *)((u32)(reply + 4) | 0x20000000), 4);

    {
        int *newProtocol = &D_00658340;
        int *initialized = &D_0065833C;
        *initialized = 1;
        *newProtocol = version == 2;
    }
    return 0;
}
