typedef int s32;

extern "C" char D_006454F0[];
struct Heap;
extern "C" void *func_005725A8(Heap *heap, unsigned size, unsigned align);

extern "C" s32 func_004F00D0(s32 arg0) {
    return (s32)func_005725A8((Heap *)D_006454F0, arg0, 0x10);
}
