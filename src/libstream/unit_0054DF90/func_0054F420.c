/* compiler: ee-gcc2.96-nsa-nogcse */
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Rec { u32 len; u32 off; u32 count; u32 pad; } Rec;
typedef struct Ctl { int sema; char pad4[0x40 - 4]; u8 *buf; int size; } Ctl;

extern Ctl D_0086F640;
extern void func_00578500(int);
extern void func_00576AD8(u8 *, int);
extern void func_00578168(Ctl *, int, int, int, int);
extern void func_0054F2C0(u8 *, u8 *, u32);

/* Rewrites a buffer of 0x1400-byte blocks in place as an MPEG stream: each block that holds a valid
 * record list gets a 00 00 01 E0 packet header carrying the record count, then the records' payloads
 * packed back to back; a block without one gets a 00 00 01 B9 end code instead. */
void func_0054F420(u8 *buf, int size)
{
    Ctl *c = &D_0086F640;

    *(u128 *)buf = 0;
    func_00578500(c->sema);
    c->buf = buf;
    c->size = size;
    func_00576AD8(buf, size);
    func_00578168(c, 2, 0, 0, 0);
    while (size > 0) {
        u8 *out = buf;
        Rec *r;
        u32 remain, off, len, count, adv;

        size -= 0x1400;
        r = (Rec *)out;
        buf = out + 0x1400;
        off = r->off;
        len = r->len;
        count = r->count;
        remain = 0x13F0;
        if (off < 4 && len != 0 && len < 0x13F0 && count != 0 && count <= 0xFFFF) {
            u32 mask = 15, inv = ~mask;
            out[5] = count;
            out[4] = count >> 8;
            out[0] = 0;
            out[1] = 0;
            out[2] = 1;
            out[3] = 0xE0;
            out += 6;
            goto body;
        top:
            if (len == 0 || len >= remain)
                goto next;
        body:
            r++;
            func_0054F2C0(out, (u8 *)r + off, len);
            adv = (off + len + mask) & inv;
            out += len;
            r = (Rec *)((u8 *)r + adv);
            remain = remain - adv - 0x10;
            off = r->off;
            len = r->len;
            if (off < 4)
                goto top;
        } else {
            out[0] = 0;
            out[1] = 0;
            out[2] = 1;
            out[3] = 0xB9;
            out[4] = 0;
            out[5] = 0;
        }
    next:;
    }
}
