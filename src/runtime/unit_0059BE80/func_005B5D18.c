/* compiler: ee-gcc2.9-991111 */
/* SDK IOP heap RPC client init (sceSifInitIopHeap shape): binds the client D_00889AC0 to the
 * IOP heap server 0x80000003, waiting with a busy delay until the server is up. Returns -1 if the
 * bind fails; once bound, clears the state word D_00658354 (checked by func_005B5F28) and
 * returns 0. */
struct SifRpcClientData { char pad[0x24]; void *serve; };
extern struct SifRpcClientData D_00889AC0;
extern int D_00658354;
int func_005B17D0(struct SifRpcClientData *cd, int rpc, int mode);

int func_005B5D18(void)
{
    int i;
    while (1) {
        if (func_005B17D0(&D_00889AC0, 0x80000003, 0) < 0)
            return -1;
        if (D_00889AC0.serve != 0) {
            D_00658354 = 0;
            break;
        }
        i = 0x100000;
        while (i--)
            ;
    }
    return 0;
}
