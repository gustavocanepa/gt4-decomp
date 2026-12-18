/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int u32;
extern "C" u32 D_008744CC;
static inline u32 log2floor(u32 n) {
    u32 z;
    __asm__("plzcw %0, %1" : "=r"(z) : "r"(n));
    return (z & 31) ^ 31;
}
extern "C" void unitStatics_00572C40__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF && initialize == 1) {
        D_008744CC = log2floor(0x1F);
    }
}
