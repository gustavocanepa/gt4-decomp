/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

struct PacketHeader {
    u16 length;
    u16 type;
};
struct WordListBlock {
    u16 length;
    u16 itemCount;
    u16 items[38];
};
struct BitsetBlock {
    u16 length;
    u16 flags;
    u8 bitCount;
    u8 bits[35];
};
struct PacketBuffer {
    PacketHeader header;
    u16 data[0x55];
};
struct Info { int data[0x2C / 4]; };
struct Owner;
extern Owner D_0064CD00;

/* A steering wheel read through the device table D_0064CD00. */
struct Wheel {
    void *vptr;
    int lock;
    char pad8[0x2C];
    int index;
    int polls;
    Info info;
};

extern "C" void func_00576788(int *);
extern "C" void func_005767C0(int *);
extern "C" int func_005554E0(Owner *o, int idx, Info *out);
extern "C" short func_0055EF50(const void *words, int index);
extern "C" void func_0055F250(PacketBuffer *destination, u32 type, const WordListBlock *words,
                               const BitsetBlock *bits, const void *sized);
extern "C" unsigned int func_00566460(unsigned int in);
extern "C" int func_005664B0(int in);
extern "C" int func_00566578(unsigned int k);
extern "C" unsigned int func_005665E8(unsigned int in);
extern "C" void *func_005A48D8(void *, int, unsigned int);

/* Polls the wheel and returns its state as a packet: the device type (1-3 by USB id), three
   words (steering, the two pedals) and 32 button bits, the top ones derived from the axes.
   The two older wheels share the steering code through a label: retail has one copy of it,
   entered from both cases after their own button code (duplicated bodies and a do/while block
   leave the first case's `or` scheduled inside the shared block). */
extern "C" PacketBuffer func_005666E0(Wheel *self)
{
    PacketBuffer result;
    WordListBlock words;
    BitsetBlock bits;
    Info info;
    int type = 0;

    func_00576788(&self->lock);
    int state = func_005554E0(&D_0064CD00, self->index, &info);
    if (state == 2) {
        info.data[7] >>= 8;
        info.data[8] >>= 8;
        info.data[1] >>= 2;
        self->info = info;
    } else {
        func_005A48D8(&self->info, 0, sizeof(Info));
    }
    words.itemCount = 0;
    bits.flags = 0;
    bits.bitCount = 0;
    if (state == 0) {
        self->polls = 0;
    } else {
        if (self->polls != 0)
            bits.flags = 3;
        self->polls++;
    }
    u32 buttons = 0;
    switch (self->info.data[0]) {
    case 0x046DC293:
        type = 1;
        buttons = 0x10000;
        buttons = func_00566460(self->info.data[10]) | buttons;
    steering:
        words.itemCount = 3;
        words.items[0] = self->info.data[1];
        words.items[1] = self->info.data[7];
        words.items[2] = self->info.data[8];
        if (func_0055EF50(&words, 0) < -0x1000) buttons |= 0x1000000;
        if (func_0055EF50(&words, 0) > 0x1000) buttons |= 0x2000000;
        if (func_0055EF50(&words, 1) >= 0x80) buttons |= 0x40000000;
        if (func_0055EF50(&words, 2) >= 0x80) buttons |= 0x80000000;
        break;
    case 0x046DC294:
        type = 2;
        buttons = 0x20000;
        buttons = func_005664B0(self->info.data[10]) | buttons;
        buttons = func_00566578(self->info.data[9]) | buttons;
        goto steering;
    case 0x046DC298:
        type = 3;
        buttons = 0x40000;
        buttons = func_005665E8(self->info.data[10]) | buttons;
        buttons |= func_00566578(self->info.data[9]);
        words.itemCount = 3;
        words.items[0] = self->info.data[1];
        words.items[1] = self->info.data[7];
        words.items[2] = self->info.data[8];
        if (func_0055EF50(&words, 1) >= 0x80) buttons |= 0x40000000;
        if (func_0055EF50(&words, 2) >= 0x80) buttons |= 0x80000000;
        break;
    }
    bits.bitCount = 0x20;
    bits.bits[0] = buttons;
    bits.bits[1] = buttons >> 8;
    bits.bits[2] = buttons >> 16;
    bits.bits[3] = buttons >> 24;
    func_0055F250(&result, type, &words, &bits, 0);
    func_005767C0(&self->lock);
    return result;
}
