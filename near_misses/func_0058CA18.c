/* compiler: ee-gcc2.9-991111 */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (b2 computed before b1 with reversed operands; arm-dependent assignment order; recomputed buffer addresses instead of b1/b2). Rewritten naturally it is 149 of 182 instructions off. Not part of the build. */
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
extern struct Entry D_0087E3F8[];
extern unsigned int D_0087E3C0[];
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
    unsigned int base, b1, b2, pa, pb;
    char *p;
    int s0, s1, s2, sa, sb;
    int n, skipped;
    unsigned i;
    u128 *dst;

    if (func_0058C740(id) < 3)
        return 0xffff6fc5;
    func_005ADF20(0);
    base = D_0087E3C0[id];
    b2 = D_00657AA0 * 2 + base;
    b1 = base + D_00657AA0;
    s0 = *(int *)(base + D_00657AB0 - 4);
    s1 = *(int *)(b1 + D_00657AB0 - 4);
    s2 = *(int *)(b2 + D_00657AB0 - 4);
    if (s0 <= s1 && s0 <= s2) {
        sa = s1; pa = b1; sb = s2; pb = b2;
    } else if (s1 <= s0 && s1 <= s2) {
        pa = base; sa = s0; pb = pa + D_00657AA0 * 2; sb = s2;
    } else {
        pa = base; sa = s0; pb = pa + D_00657AA0; sb = s1;
    }
    if (D_00657AB4 > 0) {
        if (e->count < D_00657AB4 && sa == e->seq + 1) {
            p = (char *)pa;
            e->seq = sa;
            e->count++;
        } else if (e->count < D_00657AB4 && sb == e->seq + 1) {
            p = (char *)pb;
            e->seq = sb;
            e->count++;
        } else if (sb < sa) {
            p = (char *)pa;
            e->seq = s0;
            e->count = 0;
        } else {
            p = (char *)pb;
            e->seq = sb;
            e->count = 0;
        }
    } else if (sb < sa) {
        p = (char *)pa;
        e->seq = sa;
    } else {
        p = (char *)pb;
        e->seq = sb;
    }
    if (e->jpeg) {
        if (((unsigned short *)p)[0] != 0xD8FF || ((unsigned short *)p)[1] != 0xE0FF)
            return 0xffff6fc6;
        n = (((unsigned short *)p)[9] + 15) / 16;
    } else {
        if (*(int *)p != 0x6D757069 || ((unsigned short *)p)[4] != e->width
            || ((unsigned short *)p)[5] != e->height)
            return 0xffff6fc6;
        n = (((int *)p)[1] + 15) / 16;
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
            *(unsigned short *)((out | 0x20000000) + 0x12) -= skipped * 16;
        else
            *(int *)((out | 0x20000000) + 4) -= skipped * 16;
    } else {
        func_0058BCB0(out, (u128 *)p, n);
    }
    return e->seq >= 0 ? e->seq : 0xffff6fc6;
}
