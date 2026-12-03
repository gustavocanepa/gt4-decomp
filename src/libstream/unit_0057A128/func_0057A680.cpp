/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned char u8;

/* Applies the relocation records of a loaded image: each record names a symbol (0 = the image
 * base), a patch kind and a run-length coded list of offsets. */

struct Relocator;
extern "C" u8 *func_0057A090(Relocator *self, u8 *p, unsigned int *out);
extern "C" int func_0057AB48(Relocator *self);
extern "C" void func_0057AB80(Relocator *self, int base);

struct Relocator {
    u8 *base;
    int size;
    u8 *head;
    u8 *table;
    virtual void visit(u8 *, int, int);

    void add32(int offset, int value) asm("func_0057A5D0");
    void skip(int offset, int value) asm("func_0057A578");
    void add8(int offset, int value) asm("func_0057A580");
    void add16(int offset, int value) asm("func_0057A598");
};

typedef void (Relocator::*Apply)(int offset, int value);

static inline int get32(const void *ptr) {
    const u8 *p = (const u8 *)ptr;
    int x = p[0] | (p[3] << 24);
    int y = (p[2] << 16) | (p[1] << 8);
    return x | y;
}

extern "C" void func_0057A680(Relocator *self) {
    unsigned int type, symbol, count, offset;
    Apply apply;
    unsigned int delta;
    int oldBase = func_0057AB48(self);
    if (oldBase == (int)self->base)
        return;
    bool fresh = oldBase == 0;
    u8 *symbols = self->table ? self->table + 10 : 0;
    u8 *p = self->head + 8;
    while (p = func_0057A090(self, p, &type), type != 0) {
        p = func_0057A090(self, p, &symbol);
        p = func_0057A090(self, p, &count);
        p = func_0057A090(self, p, &offset);
        int value;
        if (symbol == 0) {
            apply = &Relocator::add32;
            value = (int)self->base - oldBase;
        } else {
            value = get32(self->base + get32(symbols + symbol * 4) - 5);
            /* The lookup cannot fail here, but the original still carried and tested a
             * constant success flag: its register is what the switch compares case 1 with. */
            bool resolved = true;
            if (!resolved)
                continue;
            if (!fresh) {
                apply = &Relocator::skip;
            } else {
                switch (type) {
                case 1: apply = &Relocator::add8; break;
                case 2: apply = &Relocator::add16; break;
                case 3: apply = &Relocator::add32; break;
                }
            }
        }
        (self->*apply)(offset, value);
        int left = count - 1;
        while (left > 0) {
            int run = *p++;
            if (run >= 0x80) {
                run -= 0x7F;
                p = func_0057A090(self, p, &delta);
                left -= run;
                while (--run >= 0) {
                    offset += delta;
                    (self->*apply)(offset, value);
                }
            } else {
                run++;
                left -= run;
                while (--run >= 0) {
                    p = func_0057A090(self, p, &delta);
                    offset += delta;
                    (self->*apply)(offset, value);
                }
            }
        }
    }
    func_0057AB80(self, (int)self->base);
}
