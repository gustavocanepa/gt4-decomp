/* compiler: ee-gcc2.9-991111 */
/* sceSifInitCmd-style SIF command layer start-up (Sony SDK code built with ee-gcc 2.9): once only;
   with interrupts off, fills the command data block (the packet buffer through its uncached
   address, 32 entries) and registers the 0x80000018 handler; then sends the init command from the
   packet buffer, waits for the IOP's reply and registers the 0x80000014 handler as a tail call. */
typedef unsigned int u32;
struct CmdData {
    int active;
    void *buf;
    int size;
    int c;
    int d;
};
extern int D_00657B68;
extern struct CmdData D_00885AC0;
extern unsigned int D_008852C0[];
extern void func_00590B80(void *, void *), func_00590A60(void *, void *);
extern int func_005B72A8(void);
extern int func_005B72F8(void);
extern void func_005B0BB0(unsigned int, void (*)(void *, void *), void *);
extern unsigned int func_005B0DB0(unsigned int, void *, int, void *, void *, int);
extern int func_005B0880(int);
extern void func_005B9390(unsigned int, void (*)(void *, void *), void *);

void func_00590978(void)
{
    unsigned int *cmdp;

    if (D_00657B68)
        return;
    D_00657B68 = 1;
    func_005B72A8();
    D_00885AC0.buf = (void *)((u32)D_008852C0 | 0x20000000);
    D_00885AC0.size = 32;
    D_00885AC0.active = 1;
    D_00885AC0.c = 0;
    D_00885AC0.d = 0;
    func_005B0BB0(0x80000018, func_00590B80, &D_00885AC0);
    func_005B72F8();
    cmdp = &D_008852C0[16];
    cmdp[4] = 1;
    cmdp[5] = 1;
    func_005B0DB0(0x80000001, cmdp, 0x18, 0, 0, 0);
    while (!func_005B0880(1))
        ;
    func_005B9390(0x80000014, func_00590A60, 0);
}
