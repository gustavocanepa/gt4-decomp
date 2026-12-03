/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

struct PacketHeader {
    u16 length;
    u16 type;
};

/* A list of 16-bit values; a packet's first block. */
struct WordListBlock {
    u16 length;
    u16 itemCount;
    u16 items[38];
};

/* A bit set; a packet's second block. */
struct BitsetBlock {
    u16 length;
    u16 flags;
    u8 bitCount;
    u8 bits[35];
};

/* The packet built by func_0055F250, returned by value. */
struct PacketBuffer {
    PacketHeader header;
    u16 data[0x55];
};

struct PacketSource {
    virtual ~PacketSource();
    virtual PacketBuffer packet();
};

/* A source that merges the packets of two other sources into one. */
struct PacketMerger {
    void *vptr;
    PacketSource *first;
    PacketSource *second;
    int hasFirst;
    int hasSecond;
};

extern "C" short func_0055EF50(const void *words, int index);
extern "C" u8 func_0055F018(const void *bits, int index);
extern "C" void *func_0055F1E0(PacketBuffer *);
extern "C" void func_0055F250(PacketBuffer *destination, u32 type, const WordListBlock *words,
                               const BitsetBlock *bits, const void *sized);

/* The two halves of a centred axis: how far it is below 0x7F and above 0x80. */
static inline int below(int n) { n = 0x7F - n; if (n < 0) return 0; return n; }
static inline int above(int p) { p -= 0x80; if (p < 0) return 0; return p; }
static inline void mask(BitsetBlock *b, int flags) { b->flags &= flags; }

/* Builds one 27-word, 48-bit packet from the two sources: the first source's words and bits,
   its four axes also split into halves (words 16-23), then the second source's bits from
   bit 16 on and its first three words (words 24-26). */
extern "C" PacketBuffer func_00564C10(PacketMerger *self)
{
    PacketBuffer result;
    PacketBuffer a = self->first->packet();
    PacketBuffer b = self->second->packet();
    self->hasSecond = 0;
    int typeA = a.header.type;
    int typeB = b.header.type;
    self->hasFirst = typeA != 0;
    u32 type = (typeA << 4) | typeB;
    WordListBlock words;
    BitsetBlock bits;
    int i;
    words.itemCount = 27;
    for (i = 0; i < words.itemCount; i++)
        words.items[i] = 0;
    words.items[0] = 0x80;
    words.items[1] = 0x80;
    words.items[2] = 0x80;
    words.items[3] = 0x80;
    bits.flags = 3;
    bits.bitCount = 0x30;
    for (i = 0; i < (bits.bitCount + 7) >> 3; i++)
        bits.bits[i] = 0;

    switch (typeA) {
    case 2: case 3: case 4: case 5: {
        const WordListBlock *w = (const WordListBlock *)&a.data[0];
        for (int i = 0; i < w->itemCount; i++)
            words.items[i] = func_0055EF50(w, i);
        words.items[16] = below((s16)words.items[0]);
        words.items[17] = above((s16)words.items[0]);
        words.items[18] = below((s16)words.items[1]);
        words.items[19] = above((s16)words.items[1]);
        words.items[20] = below((s16)words.items[2]);
        words.items[21] = above((s16)words.items[2]);
        words.items[22] = below((s16)words.items[3]);
        words.items[23] = above((s16)words.items[3]);
    }
    case 1: {
        const BitsetBlock *bl = (const BitsetBlock *)func_0055F1E0(&a);
        mask(&bits, bl->flags);
        for (int i = 0; i < (bl->bitCount + 7) >> 3; i++)
            bits.bits[i] = func_0055F018(bl, i);
    }
    }
    switch (typeB) {
    case 1: case 2: case 3: {
        const BitsetBlock *bl = (const BitsetBlock *)func_0055F1E0(&b);
        mask(&bits, bl->flags);
        for (int i = 0; i < (bl->bitCount + 7) >> 3; i++)
            bits.bits[i + 2] = func_0055F018(bl, i);
        const WordListBlock *w = (const WordListBlock *)&b.data[0];
        words.items[24] = func_0055EF50(w, 0);
        words.items[25] = func_0055EF50(w, 1);
        words.items[26] = func_0055EF50(w, 2);
        self->hasSecond = 1;
    }
    }
    func_0055F250(&result, type, &words, &bits, 0);
    return result;
}
