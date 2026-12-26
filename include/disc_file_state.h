#ifndef GT4_DISC_FILE_STATE_H
#define GT4_DISC_FILE_STATE_H
/* Inferred views of the file loader's state and its embedded allocator.
 * 004B37D0 initializes the object, 004B3840 sets the loaded memory/length,
 * 004B3BA0 initializes all five words of the block pool at +0x10. */
typedef struct DiscLoadVEntry {
    short delta, index;
    int (*fn)(void *);
} DiscLoadVEntry;
typedef struct DiscBlockPool {
    unsigned blockSize;
    char *start;
    unsigned size;
    int count;
    int word10;
} DiscBlockPool;
typedef struct DiscLoadObject {
    DiscLoadVEntry *vtbl;
    char *memory;
    unsigned size;
    void *descriptor;
    DiscBlockPool pool;
} DiscLoadObject;
typedef struct DiscFileState {
    char pad0[0xA8];
    const char *a8;
    int ac;
    int b0;
    signed char *b4;
    unsigned b8;
    int bc;
    char padC0[4];
    DiscLoadObject obj;
    char padE8[4];
    int ec, f0;
} DiscFileState;
typedef char DiscBlockPoolSizeCheck[sizeof(DiscBlockPool)==0x14 ? 1 : -1];
typedef char DiscLoadObjectSizeCheck[sizeof(DiscLoadObject)==0x24 ? 1 : -1];
typedef char DiscFileStateSizeCheck[sizeof(DiscFileState)==0xF4 ? 1 : -1];
#ifdef __cplusplus
extern "C" {
#endif
void func_004B3840(DiscLoadObject *, char *, unsigned);
void func_004B3BE8(DiscBlockPool *, unsigned, char *, unsigned);
void func_004B16D8(DiscFileState *);
void func_004B1C70(DiscFileState *);
void func_004B18B0(DiscFileState *, char *);
#ifdef __cplusplus
}
#endif
#endif
