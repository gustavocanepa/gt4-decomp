/* compiler: ee-gcc2.9-as2004 */
/* modload: applies the relocation entries of one section of a loaded module.
 * Each entry patches the word at base + offset by the load base, according to
 * its MIPS relocation type; unknown types are reported and skipped. The
 * target section's address and size are passed by the caller but not used.
 * Names are inferred; the types are those of the MIPS and EE ELF ABIs. */
#include "module_relocation.h"

/* a data word that need not be aligned */
struct UnalignedWord {
    unsigned value;
} __attribute__((packed));

enum {
    R_MIPS_NONE = 0,
    R_MIPS_16 = 1,
    R_MIPS_32 = 2,
    R_MIPS_26 = 4,
    R_MIPS_HI16 = 5,
    R_MIPS_LO16 = 6,
    R_MIPS_DVP_27_S4 = 0x79,
    R_MIPS_MHI16 = 0xFA
};

extern char D_006CEFB8[]; /* "unacceptable relocation type: 0x%x, %p\n" */
extern void func_005B0750(const char *, ...);

/* The low 16 bits of an instruction as a signed immediate (inferred helper: the original sign-extends them in
 * all four cases that use it). */
static __inline__ short signedImmediate(unsigned insn) {
    return insn;
}

void func_0058B8E8(unsigned base, struct Reloc *rel, int count, unsigned addr, unsigned size) {
    int i;
    unsigned *p;
    unsigned data;
    int next;
    int type;

    for (i = 0; i < count; i++, rel++) {
        p = (unsigned *)(rel->offset + base);
        type = rel->type;
        switch (type) {
        case R_MIPS_NONE:
            break;
        case R_MIPS_32:
            data = ((struct UnalignedWord *)p)->value;
            data += base;
            ((struct UnalignedWord *)p)->value = data;
            break;
        case R_MIPS_26: /* jump target within the current 256 MB region */
            data = *p;
            data = (data & 0x03FFFFFF) << 2;
            data |= (unsigned)p & 0xF0000000;
            data += base;
            *p = (*p & 0xFC000000) | ((data << 4) >> 6);
            break;
        case R_MIPS_MHI16: /* chain of HI16 words linked by word offsets; the value is in the next entry */
            data = rel[1].offset;
            data += base;
            data = (((data >> 15) + 1) >> 1) & 0xFFFF;
            do {
                unsigned word = *p;
                *p = (word & 0xFFFF0000) | data;
                next = signedImmediate(word) * 4;
                p = (unsigned *)((char *)p + next);
            } while (next != 0);
            rel++;
            i++;
            break;
        case R_MIPS_HI16: /* the low half is in the LO16 word of the next entry */
            data = *p << 16;
            data += signedImmediate(*(unsigned *)(rel[1].offset + base));
            data += base;
            *p = (*p & 0xFFFF0000) | ((((data >> 15) + 1) >> 1) & 0xFFFF);
            break;
        case R_MIPS_16:
            data = signedImmediate(*p);
            data += base;
            *p = (*p & 0xFFFF0000) | (data & 0xFFFF);
            break;
        case R_MIPS_LO16:
            data = signedImmediate(*p);
            data += base;
            *p = (*p & 0xFFFF0000) | (data & 0xFFFF);
            break;
        case R_MIPS_DVP_27_S4:
            data = *p & 0x7FFFFFF0;
            data += base;
            *p = (*p & 0x8000000F) | (data & 0x7FFFFFF0);
            break;
        default:
            func_005B0750(D_006CEFB8, type, rel);
            break;
        }
    }
}
