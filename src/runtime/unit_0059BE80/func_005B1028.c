/* compiler: ee-gcc2.9-991111 */
/* Initialise the EE side of SIF RPC once: bring up the SIF command layer,
 * describe the packet, receive-data and client tables (uncached views) in
 * the RPC pool, register the four RPC command handlers, and, unless the IOP
 * side is already marked initialised, send the init packet, wait for the
 * IOP to answer and mark RPC initialisation done. */
typedef unsigned int u32;

struct Pool {
    int pid;
    void *packets;
    int packetCount;
    int unknown0C;
    int unknown10;
    void *receive;
    int receiveCount;
    void *clients;
    int clientCount;
    int unknown24;
};

extern int D_006582B4;
extern struct Pool D_00888240;
extern char D_00886A40[0x800], D_00887240[0x800], D_00887A40[0x800];

extern int func_005B72A8(void), func_005B72F8(void);
extern void func_005B08C8(void);
extern void func_005B0BB0(unsigned, void (*)(void *), void *);
extern void func_005B1328(void *), func_005B1700(void *), func_005B1920(void *),
    func_005B1438(void *);
extern int func_005AE0B0(unsigned);
extern int func_005AE0A0(unsigned, int);
extern int func_005B0880(int);
extern int func_005B0DB0(unsigned, void *, int, void *, void *, int);

void func_005B1028(void)
{
    u32 *packet;

    func_005B72A8();
    if (D_006582B4) {
        func_005B72F8();
        return;
    }
    D_006582B4 = 1;
    func_005B72F8();

    func_005B08C8();

    func_005B72A8();
    D_00888240.packets = (void *)((u32)D_00886A40 | 0x20000000);
    D_00888240.packetCount = 32;
    D_00888240.unknown0C = 0;
    D_00888240.unknown10 = 0;
    D_00888240.receive = (void *)((u32)D_00887240 | 0x20000000);
    D_00888240.receiveCount = 32;
    D_00888240.clients = (void *)((u32)D_00887A40 | 0x20000000);
    D_00888240.clientCount = 32;
    D_00888240.unknown24 = 0;
    D_00888240.pid = 1;
    func_005B0BB0(0x80000008, func_005B1328, &D_00888240);
    func_005B0BB0(0x80000009, func_005B1700, &D_00888240);
    func_005B0BB0(0x8000000A, func_005B1920, &D_00888240);
    func_005B0BB0(0x8000000C, func_005B1438, &D_00888240);
    func_005B72F8();

    if (func_005AE0B0(0x80000002))
        return;
    packet = (u32 *)&D_00886A40[64];
    packet[3] = 1;
    func_005B0DB0(0x80000002, packet, 16, 0, 0, 0);
    while (!func_005B0880(0))
        ;
    func_005AE0A0(0x80000002, 1);
}
