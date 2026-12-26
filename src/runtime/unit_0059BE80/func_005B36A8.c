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

struct ReadRequest {
    int semaphore;
    int *result;
    int resultSize;
    int remoteFd;
    u32 buffer;
    int size;
    int headSize;
    unsigned char head[16];
    int slot;
};

struct FileSlot {
    int remoteFd;
    int flags;
    int unknown08[2];
};

extern struct ReadRequest D_008882C0;
extern struct FileSlot D_008897C0[];
extern int D_0065833C, D_0065834C;
/* Also accessed by the RPC receive interrupt handler (func_005B23B8). */
extern volatile int D_006582B8[32];
extern char D_008899C0[], D_00888F00[], D_006D2700[];

extern int func_005ADCA0(struct SemaOptions *);
extern void func_005ADCB0(int);
extern int func_005ADCE0(int), func_005ADCC0(int);
extern void func_005B0F78(u32, int);
extern u32 func_005B2258(void *, int, int, void *, int, void *, int,
                       void (*)(void *), void *, int);
extern struct FileSlot *func_005B2348(u32);
/* The original callers supply the RPC command; the recovered callee ignores it. */
extern int func_005B27C8(int);
extern void func_005B27F8(void);

/* Read: send the file's remote descriptor and the destination's address and
 * size to the IOP. The destination is written back from the data cache unless
 * it is uncached; the bytes before its first 16-byte boundary travel in the
 * request (headSize and head, copied through the uncached view). For a no-wait
 * file the request's completion semaphore is registered in the pending table
 * (negated in the request) and the call returns 0 without waiting for the
 * reply; otherwise it returns the number of bytes read. */
int func_005B36A8(u32 fd, u32 buffer, int size)
{
    struct ReadRequest *request = &D_008882C0;
    struct FileSlot *slot;
    int semaphore, result, accepted, mode, head, i, n;
    struct SemaOptions options;

    slot = func_005B2348(fd);
    func_005B27C8(3);
    if (D_0065833C == 0 || slot == 0 || slot->flags == 0) {
        func_005B27F8();
        return -9;
    }
    mode = slot->flags;
    request->remoteFd = slot->remoteFd;
    request->slot = slot - D_008897C0;
    request->size = size;
    request->buffer = buffer;

    options.max = 1;
    options.name = D_006D2700;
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

    if ((buffer & 0xF) == 0)
        head = 0;
    else
        head = (buffer >> 4 << 4) + 16 - buffer;
    if (size < head)
        head = size;
    if (!(mode & 0x20000000))
        func_005B0F78(buffer, size);
    buffer |= 0x20000000;
    request->headSize = head;
    for (n = 0; n < head; n++)
        request->head[n] = ((unsigned char *)buffer)[n];

    if ((int)func_005B2258(D_008899C0, 3, 0, &D_008882C0, 0x30,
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
