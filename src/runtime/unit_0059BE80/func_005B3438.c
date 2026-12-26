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

struct WriteRequest {
    int semaphore;
    int *result;
    int resultSize;
    int remoteFd;
    u32 buffer;
    int size;
    int unknown18;
    int slot;
};

struct FileSlot {
    int remoteFd;
    int flags;
    int unknown08[2];
};

extern struct WriteRequest D_008882C0;
extern struct FileSlot D_008897C0[];
extern int D_0065833C, D_0065834C;
/* Also accessed by the RPC receive interrupt handler (func_005B23B8). */
extern volatile int D_006582B8[32];
extern char D_008899C0[], D_00888F00[], D_006D26E8[];

extern int func_005ADCA0(struct SemaOptions *);
extern void func_005ADCB0(int);
extern int func_005ADCE0(int), func_005ADCC0(int);
extern void func_005B0F78(void *, int);
extern u32 func_005B2258(void *, int, int, void *, int, void *, int,
                       void (*)(void *), void *, int);
extern struct FileSlot *func_005B2348(u32);
/* The original callers supply the RPC command; the recovered callee ignores it. */
extern int func_005B27C8(int);
extern void func_005B27F8(void);

/* Write: send the file's remote descriptor and the buffer's address and size
 * to the IOP, which fetches the data itself; the buffer (unless it is
 * uncached) and the request are written back from the data cache first. For a
 * no-wait file the request's completion semaphore is registered in the
 * pending table (negated in the request) and the call returns 0 without
 * waiting for the reply; otherwise it returns the number of bytes written. */
int func_005B3438(u32 fd, void *buffer, int size)
{
    struct WriteRequest *request = &D_008882C0;
    struct FileSlot *slot;
    int semaphore, result, accepted, mode, i;
    struct SemaOptions options;

    slot = func_005B2348(fd);
    func_005B27C8(2);
    if (D_0065833C == 0 || slot == 0 || slot->flags == 0) {
        func_005B27F8();
        return -9;
    }
    mode = slot->flags;
    request->remoteFd = slot->remoteFd;
    request->slot = slot - D_008897C0;
    request->buffer = (u32)buffer;
    request->size = size;

    options.max = 1;
    options.name = D_006D26E8;
    options.initial = 0;
    semaphore = func_005ADCA0(&options);
    request->result = &result;
    request->resultSize = 4;
    request->semaphore = semaphore;
    if (mode & 0x8000) {
        func_005ADCE0(D_0065834C);
        for (i = 0; i < 32; i++) {
            if (D_006582B8[i] == -1) {
                D_006582B8[i] = request->semaphore;
                request->semaphore = -request->semaphore;
                break;
            }
        }
        func_005ADCC0(D_0065834C);
    }

    if (!(mode & 0x20000000))
        func_005B0F78(buffer, size);
    func_005B0F78(request, 0x20);

    if ((int)func_005B2258(D_008899C0, 2, 0, &D_008882C0, 0x20,
                          D_00888F00, 4, 0, 0, mode & 0x8000) < 0) {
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
    if (mode & 0x8000) {
        func_005ADCB0(semaphore);
        return 0;
    }
    func_005ADCE0(semaphore);
    func_005ADCB0(semaphore);
    return result;
}
