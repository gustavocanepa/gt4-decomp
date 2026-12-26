/* compiler: ee-gcc2.96-nsa-nogcse */
/* Buffered write of req->len bytes from req->src into a 64-byte block sink (inferred): bytes
 * that complete the sink's partial block are copied into its buffer and the block is written
 * with func_00550E60; 64-aligned runs from a 64-aligned source go straight to func_00550E60;
 * a short tail is copied into the buffer. Returns the bytes added to sink->total. The meaning of
 * sink+8 ("room") is inferred from use only.
 * Matching notes: the loop is written with gotos so loop.c leaves the 64/-64 constants in the
 * loop; the two 63s are separate variables (nogcse keeps them in registers, as retail's $fp/$s7);
 * the flag shares the 'off' variable. */
typedef unsigned int u32;
typedef int s32;

struct Sink { s32 fd; u32 total; u32 room; char *buf; };
struct Stream { char pad[0xC]; Sink *sink; };
struct Req { char *src; u32 len; };

extern "C" void *func_005A4724(void *dst, const void *src, u32 n);
extern "C" void func_00550E60(s32 fd, void *src, u32 n);

extern "C" s32 func_004B11A8(void *self, Stream *st, Req *req)
{
    u32 m1 = 63, m2 = 63;
    Sink *sink;
    u32 len, room, total;
    char *buf, *src;
    sink = st->sink;
    room = sink->room;
    total = sink->total;
    buf = sink->buf;
    src = req->src;
    len = req->len;
    u32 off = room != 0;
    goto test;
fill:
    len -= room;
    func_005A4724(buf + off, src, room);
    src += room;
    total += room;
    func_00550E60(sink->fd, buf, 64);
    room = 0;
aligned:
    if ((u32)src == (((u32)src + m1) & -64)) {
        if (len == ((len + 63) & -64)) {
            func_00550E60(sink->fd, (void *)src, len);
            total += len;
            goto done;
        }
    }
    if ((u32)src == (((u32)src + m2) & -64)) {
        u32 chunk = len & -64;
        if (chunk != 0) {
            func_00550E60(sink->fd, (void *)src, chunk);
            total += chunk;
            len -= chunk;
            src += chunk;
        }
    }
    off = 1;
test:
    if (!off) goto aligned;
    off = 64 - room;
    if (len >= off) goto fill;
    func_005A4724(buf + off, src, len);
    total += len;
    room -= len;
done:
    s32 n = total - sink->total;
    sink->total = total;
    sink->room = room;
    return n;
}
