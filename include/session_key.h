#ifndef GT4_SESSION_KEY_H
#define GT4_SESSION_KEY_H

/* Session-key library, D_0064B710; func_005426D8 fills the table, so each slot's arguments are
 * those of the function it stores there. Only the slots the datagram socket uses are typed. Names
 * are inferred. `id` -1 is the entry of the datagram socket. */
typedef struct SessionKeyOps {
    char pad0[0x14];
    int (*addUser)(int id, int index, void *key);       /* func_00542EB8 */
    char pad18[0x2C - 0x18];
    int (*setKey)(int id, int index, void *key);        /* func_005433B0 */
    char pad30[0x54 - 0x30];
    void (*makeKey)(int *key);                          /* func_00543C20: 16 random words */
    void (*setCurrentKey)(int id, int index);           /* func_00542FD8 */
    void (*removeUser)(int id);                         /* func_005439F0 */
    void (*removeUsers)(unsigned int id);               /* func_00543B18: all of that kind */
    char pad64[0x7C - 0x64];
} SessionKeyOps;

typedef char SessionKeyOpsSizeCheck[sizeof(SessionKeyOps) == 0x7C ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif

extern SessionKeyOps *D_0064B710;

/* Copies the 0x80-byte key that new entries of a kind start with: -1, 0x80000000 or any other id.
 * Clears it for a null key. Returns the copy. */
void *func_00538760(int id, char *key);

#ifdef __cplusplus
}
#endif

#endif
