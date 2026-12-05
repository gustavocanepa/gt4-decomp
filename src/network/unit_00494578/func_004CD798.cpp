/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Buf {
    char pad0[8];
    u8 *data;
};
struct Fs {
    char pad0[4];
    void *cache;
    char pad8[0x50 - 8];
    u32 unk50;
    s32 unk54;
    u32 unk58;
    s32 unk5C;
};

extern "C" {
Buf *func_004CA820(void *, u32) throw();
void func_004CA938(void *, void *) throw();
}

static inline u32 get16(u8 *p) { return (p[1] << 8) | p[0]; }

/* Reads FAT12 entry n from the first FAT copy; -5 when a sector cannot be read. */
extern "C" s32 func_004CD798(Fs *fs, s32 n)
{
    u32 off = n + n / 2;
    u32 sect = off / fs->unk50;
    u32 pos = off % fs->unk50;
    Buf *b = func_004CA820(fs->cache, fs->unk54 + sect);
    Buf *b2;
    u32 cur;

    if (b == 0) {
        return -5;
    }
    if (pos == fs->unk50 - 1) {
        b2 = func_004CA820(fs->cache, fs->unk54 + sect + 1);
        if (b2 == 0) {
            func_004CA938(fs->cache, b);
            return -5;
        }
        cur = (*b2->data << 8) | b->data[pos];
        func_004CA938(fs->cache, b2);
    } else {
        /* Contrived: the value variable is first seeded with the byte offset and then read
         * through itself. The copy emits no instruction, but it is the only assignment whose
         * upper bits the compiler cannot prove clear, which keeps the 16-bit truncation after
         * the shift below (and the branch instead of a conditional move). */
        cur = pos;
        cur = get16(b->data + cur);
    }
    func_004CA938(fs->cache, b);
    if (n & 1) {
        cur = (u16)(cur >> 4);
    } else {
        cur &= 0xFFF;
    }
    return cur;
}
