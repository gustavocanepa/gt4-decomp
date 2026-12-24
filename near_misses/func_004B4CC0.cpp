/* NOT MATCHING: 25 of 100 instructions differ. Not part of the build. Default profile.
 * D359 (prototype sweep): own definition takes the int size the matched callers func_004B7C20/func_004B7D18 pass (0x100, unused here); equal count.
 * Levers found (D40): the prefix loop as a guarded do-while over a Cell pointer (gives retail's
 * hoisted 3/4/5/2 constants and beql chain), the whole-text copy as an inline copy16 helper
 * (fresh d/s pseudos, retail's a0/a1 and the v1 copy of the char), default profile (gcse reuses
 * the first f->len byte load as lbu + sll 24 for the copy guard).
 * Left: retail's skip loop adds a register-held 1 to pos (addu a2,a2,v1) and its copy loop is
 * not strength-reduced (dst + n*2 and text + pos*2 recomputed, text reloaded every pass); ours
 * reduces both to pointers and hoists the text load. */
/* Builds the display string for an input field: either the first `len` characters of the
 * edit text after the leading prefix cells, or (len <= 0) the whole rendered text. */
typedef unsigned short u16;
struct Cell { signed char type; signed char width; char pad[6]; };
struct Page { char pad[0x234]; int count; Cell cells[(0x41C - 0x238) / 8]; char tail[4]; };
struct Edit { char pad[0x18]; u16 *text; char pad1C[0x234 - 0x1C]; };
struct Field { char pad; signed char len; };
extern "C" void func_004B4CA0(void *o, u16 *buf, int n);

static inline void copy16(u16 *d, const u16 *s)
{
    while ((*d++ = *s++) != 0)
        ;
}
extern "C" void func_004B4CC0(char *o, Field *f, u16 *dst, int size) {
    u16 buf[0x100];
    int skip = 0;
    Page *page = (Page *)(o + (1 - *(int *)(o + 0x858)) * 0x41C);
    int i;
    i = 0;
    if (page->count > 0) do {
        Cell *c = &page->cells[i];
        signed char t = c->type;
        if (t == 3)
            break;
        if (t == 4)
            break;
        if (t == 5)
            break;
        if (t == 2)
            skip += c->width;
    } while (++i < page->count);
    func_004B4CA0(o, buf, 0x100);
    if (f->len > 0) {
        int pos = 0;
        int k;
        for (k = 0; k < skip; k++)
            pos++;
        int n = 0;
        for (k = 0; k < f->len; k++)
            dst[n++] = (*(u16 **)(o + 0x18))[pos++];
        dst[n] = 0;
    } else {
        copy16(dst, buf);
    }
}
