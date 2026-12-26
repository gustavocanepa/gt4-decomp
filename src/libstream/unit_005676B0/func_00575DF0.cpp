/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

extern char D_008744D0[];

extern "C" s32 func_00575D00(void);
struct Heap;
extern "C" void *func_005725A8(Heap *heap, unsigned size, unsigned align);

extern "C" void *func_00575DF0(s32 n) {
    return func_005725A8((Heap *)D_008744D0, func_00575D00() - n, 0x10);
}
