/* compiler: ee-gcc2.9-991111 */
/* Camera frame fetch: of the three ring buffers at D_0087E3C0[id] (D_00657AA0 bytes apart, each
   ending in a sequence word at D_00657AB0 - 4), drop the oldest, pick the frame that continues
   the stream (or the newest), check its JPEG / 'ipum' header and copy it out in 16-byte rows. */
typedef unsigned int u128 __attribute__((mode(TI)));

struct Entry {
    int x;
    int state;
    int count;
    int seq;
    int a;
    int width;
    int height;
    int b[2];
    int jpeg;
};

/* uncompressed frame header: 'ipum', payload size, frame size */
struct IpumHeader {
    unsigned int magic;
    int size;
    unsigned short width;
    unsigned short height;
};

/* JPEG frame: SOI, APP0 marker; the payload length is the halfword at 0x12 */
struct JpegHeader {
    unsigned short soi;
    unsigned short app0;
    unsigned short pad[7];
    unsigned short size;
};

extern struct Entry D_0087E3F8[];
extern char *D_0087E3C0[];
extern int D_00657AA0;
extern int D_00657AB0;
extern int D_00657AB4;
extern char D_00657A98;
extern char D_00657A99;
unsigned int func_0058C740(int);
void func_005ADF20(int);
u128 *func_0058BCB0(unsigned addr, const u128 *src, int n);

int func_0058CA18(int id, unsigned out)
{
    struct Entry *e = &D_0087E3F8[id];
    char *base, *pa, *pb, *p;
    int s0, s1, s2, sa, sb;
    int n, skipped;
    unsigned i;
    u128 *dst;

    if (func_0058C740(id) < 3)
        return 0xffff6fc5;
    func_005ADF20(0);
    base = D_0087E3C0[id];
    s0 = *(int *)(base + D_00657AB0 - 4);
    s1 = *(int *)(base + D_00657AA0 + D_00657AB0 - 4);
    s2 = *(int *)(base + D_00657AA0 * 2 + D_00657AB0 - 4);
    if (s0 <= s1 && s0 <= s2) {
        sa = s1; sb = s2;
        pa = base + D_00657AA0; pb = base + D_00657AA0 * 2;
    } else if (s1 <= s0 && s1 <= s2) {
        sa = s0; sb = s2;
        pa = base; pb = base + D_00657AA0 * 2;
    } else {
        sa = s0; sb = s1;
        pa = base; pb = base + D_00657AA0;
    }
    if (D_00657AB4 > 0) {
        if (e->count < D_00657AB4 && sa == e->seq + 1) {
            p = pa;
            e->seq = sa;
            e->count++;
        } else if (e->count < D_00657AB4 && sb == e->seq + 1) {
            p = pb;
            e->seq = sb;
            e->count++;
        } else if (sb < sa) {
            p = pa;
            e->seq = s0;
            e->count = 0;
        } else {
            p = pb;
            e->seq = sb;
            e->count = 0;
        }
    } else if (sb < sa) {
        p = pa;
        e->seq = sa;
    } else {
        p = pb;
        e->seq = sb;
    }
    if (e->jpeg) {
        struct JpegHeader *h = (struct JpegHeader *)p;
        if (h->soi != 0xD8FF || h->app0 != 0xE0FF)
            return 0xffff6fc6;
        n = (h->size + 15) / 16;
    } else {
        struct IpumHeader *h = (struct IpumHeader *)p;
        if (h->magic != 0x6D757069 || h->width != e->width || h->height != e->height)
            return 0xffff6fc6;
        n = (h->size + 15) / 16;
    }
    if (D_00657A98 && !D_00657A99) {
        dst = (u128 *)(out | 0x30000000);
        skipped = 0;
        for (i = 0; i < n; i++) {
            if (*(unsigned int *)p != 0xFFFFFFFF) {
                *dst = *(u128 *)p;
                dst++;
            } else {
                skipped++;
            }
            p += 16;
        }
        if (e->jpeg)
            ((struct JpegHeader *)(out | 0x20000000))->size -= skipped * 16;
        else
            ((struct IpumHeader *)(out | 0x20000000))->size -= skipped * 16;
    } else {
        func_0058BCB0(out, (u128 *)p, n);
    }
    return e->seq >= 0 ? e->seq : 0xffff6fc6;
}
