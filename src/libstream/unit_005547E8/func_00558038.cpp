/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Drains a stream into its ring buffer in 0x800-byte reads while forced or while the buffer holds less
   than 0x5000 bytes, as long as it has room for a whole read; returns the bytes read. */
typedef int s32;
struct Req { s32 p; s32 n; };
struct Ring {
    s32 x0, x4, used, freeSpace;
    s32 size() const { return used; }
    s32 space() const { return freeSpace < 0 ? 0 : freeSpace; }
    void write(s32 src, s32 n);
};
struct Self { char pad[0x630]; Ring ring; char pad2[0x75C - 0x640]; s32 x75C; };
extern "C" s32 func_004AF8B8(Self *, Req *);
extern "C" void func_006111F0(Ring *, s32, s32);
inline void Ring::write(s32 src, s32 n) { func_006111F0(this, src, n); }
extern "C" s32 func_00558038(Self *s, s32 force) {
    s32 total = 0;
    while ((force || s->ring.size() < 0x5000) && s->ring.space() >= 0x800) {
        Req r;
        r.p = s->x75C;
        r.n = 0x800;
        s32 n = func_004AF8B8(s, &r);
        s->ring.write(s->x75C, n);
        total += n;
        if (n != 0x800)
            break;
    }
    return total;
}
