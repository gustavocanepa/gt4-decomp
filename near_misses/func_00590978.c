/* compiler: ee-gcc2.9-991111 */
/* NOT MATCHING: 9 of 58 instructions differ. Not part of the build.
 *
 * sceSifMInitRpc-style setup (Sony SDK, ee-gcc 2.9): once only, fills the request block at
 * D_00885AC0 (size 0x20, active, uncached buffer D_008852C0 | 0x20000000), registers command
 * handler 0x80000018, sends command 0x80000001 from the buffer + 0x40, waits for completion and
 * tail-calls the 0x80000014 registration. All 9 rows are one register swap: retail gives v0 to
 * the uncached buffer address and v1 to &D_00885AC0, this draft the other way round (and so one
 * store moves). Earlier attempts: 120 store orders, volatile fields (7, but chains the stores in a
 * way the original likely did not), int[5] layout, base locals, inline setters. */
struct RpcData { int active; int buf; int size; int c; int d; };
struct Cmd { char hdr[0x10]; int a; int b; };
extern int D_00657B68;
extern struct RpcData D_00885AC0;
extern char D_008852C0[];
void func_005B72A8(void);
void func_005B72F8(void);
void func_005B0BB0(int, void (*)(void *), void *);
void func_005B0DB0(int, void *, int, int, int, int);
int func_005B0880(int);
void func_00590B80(void *);
void func_00590A60(void *);
void func_005B9390(int, void (*)(void *), int);
void func_00590978(void) {
    struct Cmd *cmd;
    if (D_00657B68 != 0) return;
    D_00657B68 = 1;
    func_005B72A8();
    D_00885AC0.size = 0x20;
    D_00885AC0.active = 1;
    D_00885AC0.buf = (int)D_008852C0 | 0x20000000;
    D_00885AC0.c = 0;
    D_00885AC0.d = 0;
    func_005B0BB0(0x80000018, func_00590B80, &D_00885AC0);
    func_005B72F8();
    cmd = (struct Cmd *)(D_008852C0 + 0x40);
    cmd->a = 1;
    cmd->b = 1;
    func_005B0DB0(0x80000001, cmd, 0x18, 0, 0, 0);
    while (!func_005B0880(1));
    func_005B9390(0x80000014, func_00590A60, 0);
}
