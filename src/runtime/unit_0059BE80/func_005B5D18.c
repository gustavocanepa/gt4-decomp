/* compiler: ee-gcc2.9-991111 */
/* SIF RPC bind with retry: SDK-side client setup for an IOP RPC server (sceSifBindRpc style).
 * The client record follows sceSifClientData: `serve` becomes non-null once the IOP side has
 * registered the server, so the bind is repeated (with a busy wait between tries) until then. */

typedef struct {
    char rpc_header[0x24];  /* sceSifRpcData + command/buffers, not touched here */
    void *serve;            /* server handle, set by the IOP once it accepted the bind */
    char unknown28[0x40 - 0x28];
} SifClient;

extern int D_00658354;      /* "bound" state of this RPC client, cleared once bound */
extern SifClient D_00889AC0;

/* sceSifBindRpc(client, server id, mode) */
int func_005B17D0(SifClient *client, unsigned int server_id, int mode);

/* One pipeline stall of the busy-wait loop. */
static inline void delay_nop(void)
{
    __asm__ volatile ("nop");
}

int func_005B5D18(void)
{
    int spin;

    while (1) {
        if (func_005B17D0(&D_00889AC0, 0x80000003, 0) < 0)
            return -1;
        if (D_00889AC0.serve != 0) {
            D_00658354 = 0;
            break;
        }
        /* Server not registered yet: wait roughly 0x100000 * 4 cycles, then bind again. */
        spin = 0x100000;
        do {
            spin--;
            delay_nop();
            delay_nop();
            delay_nop();
            delay_nop();
        } while (spin != -1);
    }
    return 0;
}
