struct Heap;
extern "C" void *func_005725A8(Heap *heap, unsigned size, unsigned align);
extern Heap D_008744D0;
extern "C" void *func_00575E60(int align, unsigned size) {
    return func_005725A8(&D_008744D0, size, align);
}
