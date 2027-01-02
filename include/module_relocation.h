#ifndef MODULE_RELOCATION_H
#define MODULE_RELOCATION_H

/* Relocation entries of a module loaded at run time, as func_00589128 builds them and func_0058B770 finds
 * them in the module's sections. offset is relative to the load base. Names are inferred. */
struct Reloc {
    unsigned offset;
    unsigned char type;         /* MIPS / EE ELF relocation type */
    unsigned char extra[3];
};

typedef char RelocSizeCheck[sizeof(struct Reloc) == 8 ? 1 : -1];

/* Applies count entries for a module loaded at base. addr and size describe the target section; the function
 * does not use them. */
void func_0058B8E8(unsigned base, struct Reloc *rel, int count, unsigned addr, unsigned size);

#endif
