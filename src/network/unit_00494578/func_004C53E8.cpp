/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
// Borrowed digit/style tables shared with the adjacent text formatter.
extern u16 D_006B9980[], D_006B9998[], D_006B99B0[];
extern "C" int func_004C9330(u8 *);
extern "C" int func_004C8ED0(u16 *);
extern "C" void func_004C8F08(u16 *, u16 *);
// The caller supplies bounded, nonempty ASCII digits in reverse order via
// 004C5BF8. Build the grouped numeral text in a temporary buffer; capacity
// is measured in bytes and includes the terminating 16-bit character.
extern "C" void func_004C53E8(u16 *out, u8 *digits, int kind, u32 capacity) {
    u16 buffer[40];
    u16 *write = buffer;
    u16 *table;
    if (kind == 13) table = D_006B9980;
    else table = D_006B9998;
    int length = func_004C9330(digits);
    u8 *cursor = digits + length - 1;
    if (*cursor != '0') *write++ = table[*cursor - '0'];
    --cursor;
    int position = 1;
    if (position < length) {
        do {
            u16 glyph = 0;
            if (*cursor != '0') glyph = table[*cursor - '0'];
            int place = position % 4;
            if (place == 0) {
                // Suppress a group unit when all four positions are zero.
                u8 *scan = cursor;
                int zeros = 0;
                while (zeros < 4 && scan != digits && *scan == '0') {
                    ++zeros;
                    --scan;
                }
                if (zeros != 4) {
                    *write++ = D_006B99B0[position / 4 + 1];
                    if (glyph) *write++ = glyph;
                }
            } else if (*cursor != '0') {
                u16 unit;
                if (place == 1) unit = table[10];
                else unit = D_006B99B0[place - 2];
                *write++ = unit;
                // A unit implies one when no explicit digit is emitted.
                if (*cursor != '1') *write++ = glyph;
            }
            ++position;
            --cursor;
        } while (position < length);
    }
    *write = 0;
    if (capacity < (u32)(func_004C8ED0(buffer) * 2 + 2)) {
        *out = 0;
        return;
    }
    func_004C8F08(out, buffer);
}
