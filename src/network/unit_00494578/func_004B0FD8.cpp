typedef int s32;
typedef unsigned int u32;

struct Stream {
    s32 chan;
    s32 total;
    u32 fill;
    char *buf;
};
struct Limits { char pad[0x90]; s32 max; };
struct Writer {
    s32 f0;
    Limits *lim;
    s32 f8;
    Stream *st;
};
struct Data {
    char *p;
    u32 len;
};

extern "C" void func_00550D88(s32, void *, unsigned);
extern "C" void *func_005A4724(void *, const void *, unsigned);
extern "C" void *func_005A47D4(void *, const void *, u32);

/* The pad is a 64-bit local: its truncation at the call is what loop.c hoists as $fp = 0x3F. */
static inline u32 alignUp(u32 x, u32 pad) { return (x + pad) & ~0x3F; }

extern "C" s32 func_004B0FD8(void *unused, Writer *w, Data *d) {
    Stream *st = w->st;
    s32 total = st->total;
    u32 fill = st->fill;
    char *buf = st->buf;
    char *src = d->p;
    u32 len = d->len;
    s32 ret;
    long pad = 0x3F;

    for (;;) {
        if (fill != 0) {
            if (fill >= len) {
                func_005A4724(src, buf - fill + 0x40, len);
                fill -= len;
                total += len;
                break;
            }
            func_005A4724(src, buf - fill + 0x40, fill);
            src += fill;
            len -= fill;
            total += fill;
            fill = 0;
        }
        if ((u32)src == (((u32)src + 0x3F) & ~0x3F) && len == ((len + 0x3F) & ~0x3F)) {
            total += len;
            func_00550D88(st->chan, src, len);
            break;
        } else {
            u32 a = alignUp((u32)src, pad);
            if ((u32)src == a) {
                u32 n = len & ~0x3F;
                if (n != 0) {
                    func_00550D88(st->chan, src, n);
                    src += n;
                    len -= n;
                    total += n;
                }
            } else {
                u32 e = ((u32)src + len) & ~0x3F;
                if (a < e) {
                    u32 n = e - a;
                    func_00550D88(st->chan, (void *)a, n);
                    func_005A47D4(src, (void *)a, n);
                    src += n;
                    total += n;
                    len -= n;
                }
            }
            fill = 0x40;
            func_00550D88(st->chan, buf, 0x40);
        }
    }
    if (w->lim->max < total)
        total = w->lim->max;
    ret = total - st->total;
    st->total = total;
    st->fill = fill;
    return ret;
}
