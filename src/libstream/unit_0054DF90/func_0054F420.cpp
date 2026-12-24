/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"

/* Chunk header the stream reader leaves in front of each payload piece of a sector. */
struct Chunk {
    u32 size;    /* payload bytes */
    u32 offset;  /* payload start, relative to the end of this header */
    u32 length;  /* PES packet length (first chunk of a sector only) */
    u32 pad;

    Chunk *skip(u32 n) { return (Chunk *)((u8 *)this + n); }
};

struct StreamThread {
    s32 sema;
    char pad4[0x3C];
    u8 *buf;
    s32 size;
};

extern StreamThread D_0086F640;
extern "C" void func_00578500(s32 sema);
extern "C" void func_00576AD8(void *buf, s32 size);
extern "C" s32 func_00578168(void *t, s32 cmd, s32 a, void *b, s32 c);
extern "C" void func_0054F2C0(void *dst, const void *src, u32 n);

static inline u8 *put(u8 *out, const u8 *src, u32 n)
{
    func_0054F2C0(out, src, n);
    return out + n;
}

static inline u32 alignUp(u32 v, u32 a)
{
    u32 m = a - 1;
    return (v + m) & ~m;
}

/*
 * Clears the first 16 bytes of buf, hands buf/size to the stream thread
 * (command 2) to be filled, then rewrites every 0x1400-byte sector in place.
 * A sector whose first chunk header is valid (offset < 4, 0 < size < 0x13F0,
 * 0 < length <= 0xFFFF) becomes an MPEG video PES packet: 00 00 01 E0, the
 * 16-bit big-endian length, then the payload of each chunk copied in turn;
 * chunks are 16-byte aligned and the copy stops at the first chunk whose
 * header is invalid or that does not fit in the rest of the sector. Any other
 * sector becomes an MPEG program end code (00 00 01 B9 00 00).
 */
extern "C" void func_0054F420(void *input, s32 size)
{
    u8 *buf = (u8 *)input;
    *(u128 *)buf = 0;
    StreamThread *t = &D_0086F640;
    func_00578500(t->sema);
    t->buf = buf;
    t->size = size;
    func_00576AD8(buf, size);
    func_00578168(t, 2, 0, 0, 0);

    while (size > 0) {
        u8 *out = buf;
        Chunk *c = (Chunk *)buf;
        size -= 0x1400;
        buf += 0x1400;
        u32 offset = c->offset;
        u32 len = c->size;
        u32 pesLength = c->length;
        u32 hdr = sizeof(Chunk);
        u32 remain = 0x1400 - hdr;
        if (offset < 4 && len != 0 && len < remain && pesLength != 0 && pesLength <= 0xFFFF) {
            out[0] = 0;
            out[1] = 0;
            out[2] = 1;
            out[3] = 0xE0;
            out[4] = pesLength >> 8;
            out[5] = pesLength;
            out += 6;
            do {
                c++;
                out = put(out, (u8 *)c + offset, len);
                u32 adv = alignUp(offset + len, hdr);
                c = c->skip(adv);
                remain = remain - adv - hdr;
                offset = c->offset;
                len = c->size;
            } while (offset < 4 && len != 0 && len < remain);
        } else {
            out[0] = 0;
            out[1] = 0;
            out[2] = 1;
            out[3] = 0xB9;
            out[4] = 0;
            out[5] = 0;
        }
    }
}
