/* compiler: ee-gcc2.9-991111 */
typedef unsigned int u32;

/* Partial SDK layouts, recovered from this routine and its RPC siblings. */
struct SemaOptions {
    int attr;
    int max;
    int initial;
    int unknown0C;
    int unknown10;
    const char *name;
};

struct IoctlPayload {
    char bytes[0x400];
};

struct IoctlRequest {
    int semaphore;
    int *result;
    int resultSize;
    int remoteFd;
    int command;
    struct IoctlPayload payload;
    int field414;
    int field418;
    int argumentSize;
};

struct FileSlot {
    int remoteFd;
    int flags;
    int unknown08[2];
};

extern struct IoctlRequest D_008882C0;
extern void *D_00888288;
extern int D_0065833C, D_0065834C, D_00658338;
/* Also accessed by the RPC receive interrupt handler (func_005B23B8). */
extern volatile int D_006582B8[32];
extern char D_008899C0[], D_00888F00[], D_00888F50[], D_006D2718[];

extern int func_005ADCA0(struct SemaOptions *);
extern void func_005ADCB0(int);
extern int func_005ADCE0(int), func_005ADCC0(int);
extern void func_005B0F78(void *, int);
extern u32 func_005B2258(void *, int, int, void *, int, void *, int,
                       void (*)(void *), void *, int);
extern struct FileSlot *func_005B2348(u32);
/* The original callers supply the RPC command; the recovered callee ignores it. */
extern int func_005B27C8(int);
extern void func_005B27F8(void), func_005B28F0(void);

/* Handle local pending-request queries, or send a file-control request to the
 * IOP. The synchronous RPC retains a pointer to the stack result until the
 * completion semaphore is signalled. */
int func_005B3968(u32 fd, int command, void *argument)
{
    struct IoctlRequest *request = &D_008882C0;
    struct FileSlot *slot;
    int semaphore, result, accepted;
    int one = 1;
    struct SemaOptions options;

    slot = func_005B2348(fd);
    func_005B27C8(5);
    D_00888288 = argument;
    if (D_0065833C == 0)
        func_005B28F0();
    if (slot == 0 || slot->flags == 0) {
        func_005B27F8();
        return -9;
    }

    /* These request fields are cleared for all three local commands as well. */
    request->field414 = 0;
    request->field418 = 0;
    switch (command) {
    case 1: {
        int i;
        func_005ADCE0(D_0065834C);
        i = 0;
        for (; i < 32; i++) {
            if (D_006582B8[i] != -one)
                break;
        }
        if (i == 32)
            *(int *)D_00888288 = 0;
        else
            *(int *)D_00888288 = 1;
        func_005ADCC0(D_0065834C);
        break;
    }
    case 2:
        /* Read the 32-bit result from the selected uncached reply slot. */
        *(int *)argument = *(int *)((u32)(D_00888F50 + D_00658338 * 0x440) | 0x20000000);
        break;
    case 3:
        *(long long *)argument = *(long long *)((u32)(D_00888F50 + D_00658338 * 0x440) | 0x20000000);
        break;
    default:
        goto remote;
    }
    func_005B27F8();
    return 0;

remote:
    request->remoteFd = slot->remoteFd;
    request->command = command;
    if (argument == 0) {
        request->argumentSize = 0;
    } else {
        request->argumentSize = 0x400;
        request->payload = *(struct IoctlPayload *)argument;
    }

    options.max = 1;
    options.name = D_006D2718;
    options.initial = 0;
    semaphore = func_005ADCA0(&options);
    request->resultSize = 4;
    request->result = &result;
    request->semaphore = semaphore;
    func_005B0F78(&D_008882C0, 0x420);

    /* Preserve the signed error test used by the original caller. */
    if ((int)func_005B2258(D_008899C0, 5, 0, &D_008882C0, 0x420,
                          D_00888F00, 4, 0, 0, 0) < 0) {
        func_005ADCB0(semaphore);
        func_005B27F8();
        return -11;
    }

    accepted = *(int *)((u32)D_00888F00 | 0x20000000);
    func_005B27F8();
    if (accepted == 0) {
        func_005ADCB0(semaphore);
        return -11;
    }
    func_005ADCE0(semaphore);
    func_005ADCB0(semaphore);
    return result;
}
