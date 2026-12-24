/* compiler: ee-gcc2.9-991111 */
/* sceSifMInitRpc (Mrpc client, Sony SDK): runs once. With interrupts off it sets up the packet
 * pool at D_00885AC0 (the uncached view of the 32-packet table D_008852C0, two unused words, then
 * marks it active) and registers the request-end handler for command 0x80000018 with the pool as
 * its argument. It then sends command 0x80000001 to the IOP from the second packet, waits until
 * SIF register 1 is set, and registers func_00590A60 for the IOP reset notification 0x80000014. */
struct Slot { int p0; int p4; int p8; int pc; unsigned flags; struct Slot *self; int id; int p1c; int pad[8]; };
struct Pool { int cnt; struct Slot *slots; int n; int unused1; int unused2; };
extern int D_00657B68;
extern struct Pool D_00885AC0;
extern struct Slot D_008852C0[32];
extern int func_005B72A8(void);
extern int func_005B72F8(void);
extern void func_005B0BB0(unsigned int, void (*)(void *, void *), void *);
extern int func_005B0DB0(int, void *, int, void *, void *, int);
extern int func_005B0880(int);
extern void func_00590B80(void *, void *);
extern void func_00590A60(int, void *);
extern int func_005B9390(int, void (*)(int, void *), void *);

void func_00590978(void) {
    unsigned int *cmdp;

    if (D_00657B68 != 0) return;
    D_00657B68 = 1;

    func_005B72A8();
    D_00885AC0.slots = (struct Slot *)((unsigned int)D_008852C0 | 0x20000000);
    D_00885AC0.n = 32;
    D_00885AC0.unused1 = 0;
    D_00885AC0.unused2 = 0;
    D_00885AC0.cnt = 1;
    func_005B0BB0(0x80000018, func_00590B80, &D_00885AC0);
    func_005B72F8();

    cmdp = (unsigned int *)&D_008852C0[1];
    cmdp[4] = 1;
    cmdp[5] = 1;
    func_005B0DB0(0x80000001, cmdp, 0x18, 0, 0, 0);
    while (!func_005B0880(1));

    func_005B9390(0x80000014, func_00590A60, 0);
}
