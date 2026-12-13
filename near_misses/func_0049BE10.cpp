/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (function-scope q/off reused for each packet; D_0084AF30 re-read; single-use w locals; else-arm store order reversed). Rewritten naturally it is 130 of 176 instructions off. Not part of the build. */
/* Queues up to four DMA-ref + VIF UNPACK packets (one always; one each for a1, a2 and a3, the last
 * only while D_0084AF3C is set), flushing through func_0049BBF0 first when D_0084AF30 would pass 64,
 * then updates the counters and the byte table D_0084AF40. q and off hold each packet's qword count
 * and unpack offset in turn. */
struct State {
    char p0[0x14]; int count; char p18[0x1f8 - 0x18];
    unsigned *cursor; char p1fc[0x1020 - 0x1fc]; int total; int weight;
};
extern unsigned char D_00624C70;
extern int D_0084AF30;
extern int D_0084AF34;
extern int D_0084AF38;
extern int D_0084AF3C;
extern unsigned char D_0084AF40[];
extern "C" void func_0049BBF0() throw();
static inline unsigned *emit(unsigned *p, int qwc, unsigned addr, int num, unsigned cmd, int offset)
{
    p[0] = qwc | 0x30000000;
    p[1] = addr & 0x0FFFFFFF;
    p[2] = 0;
    p[3] = (num << 16) | cmd | offset;
    return p + 4;
}
extern "C" void func_0049BE10(State *s, int n, unsigned a0, unsigned a1, unsigned a2, unsigned a3, unsigned char *bytes)
{
    if (s->count == 0) return;
    if (n < 3) return;
    if (n > 0x40) return;
    int r = (n + 3) & ~3;
    int base = D_0084AF30;
    if (base + r > 0x40) {
        func_0049BBF0();
        D_00624C70 = 1;
        D_0084AF34 = 0;
        D_0084AF38 = 0;
        D_0084AF3C = 0;
        D_0084AF30 = 0;
        base = 0;
    }
    int q = (r * 3) >> 2;
    int off;
    unsigned *p = s->cursor;
    p = emit(p, q, a0, r, 0x6800C000, base);
    if (a1) {
        int m = (n + 1) & ~1;
        q = m >> 1;
        off = D_0084AF30 + 0x40;
        p = emit(p, q, a1, m, 0x6400C000, off);
    }
    if (a2) {
        q = r >> 2;
        off = D_0084AF30 + 0x80;
        p = emit(p, q, a2, r, 0x6E00C000, off);
    }
    if (a3) {
        off = D_0084AF3C;
        if (off) {
            q = (r * 3) >> 2;
            off += D_0084AF30;
            p = emit(p, q, a3, r, 0x6800C000, off);
        }
    }
    s->cursor = p;
    s->total += n;
    D_0084AF30 += n;
    if (bytes) {
        int k = *bytes++;
        for (int i = 0; i < k; i++) {
            D_0084AF40[D_0084AF34] = bytes[i];
            int w = bytes[i] - 2;
            s->weight += w;
            D_0084AF34++;
        }
    } else {
        int w = n - 2;
        s->weight += w;
        D_0084AF40[D_0084AF34] = n;
        D_0084AF34++;
    }
}
