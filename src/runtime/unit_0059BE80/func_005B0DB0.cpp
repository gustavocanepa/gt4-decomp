/* compiler: ee-gcc2.9-991111 */
typedef int s32;

struct Packet;
extern "C" s32 func_005B0C78(s32, s32, Packet *, s32, void *, void *, s32);

extern "C" s32 func_005B0DB0(s32 a, Packet *b, s32 c, void *d, void *e, s32 f) {
    return func_005B0C78(a, 0, b, c, d, e, f);
}
