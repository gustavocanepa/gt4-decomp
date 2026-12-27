/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Loads one texture's GS registers into the scratchpad register cache.
 *
 * t points at a 40-byte block of GS register values (TEX0, TEX1, MIPTBP1, MIPTBP2, CLAMP). When the
 * texture override in D_00624CC0 is enabled, the fields selected by its masks keep the values
 * already cached instead of the incoming ones. TEX0 is cached with its CLUT load control cleared;
 * when the texture asks for a CLUT load it is also cached as the load copy, switched to an 8-bit
 * indexed format with CSA 0 if it named a CLUT offset. A mipmapped texture gets the global LOD bias
 * (scaled by TEX1.L) added to TEX1.K and its MIPTBP1, and MIPTBP2 once more than three levels are
 * used. Every register written is flagged in the dirty word at 0x1D8. */
#include "spr.h"
typedef unsigned long u64;

/* Inverts x with one `not` instruction. The helper and its name are inferred. */
static inline u64 not64(u64 x) {
    u64 r;
    __asm__("not %0, %1" : "=r"(r) : "r"(x));
    return r;
}

/* The GS register values of one texture. */
struct TexRegs {
    u64 tex0;
    u64 tex1;
    u64 miptbp1;
    u64 miptbp2;
    u64 clamp;
};

/* Texture override: fields set in a mask are kept from the cached registers. */
struct TexOverride {
    u64 tex0Mask;
    u64 tex1Mask;
    u64 clampMask;
    unsigned short flags;
    char pad1a[2];
    unsigned char enabled;
};

/* GS TEX1 register. */
union Tex1 {
    u64 bits;
    struct {
        u64 lcm : 1, pad1 : 1, mxl : 3, mmag : 1, mmin : 3, mtba : 1, pad10 : 9, l : 2, pad21 : 11,
            k : 12, pad44 : 20;
    } f;
};

/* Scratchpad state at 0x70002000: the cached texture registers. */
struct Spr {
    char pad0[0x44];
    int lodBias;
    char pad48[0x1A8 - 0x48];
    u64 clamp;
    u64 tex0Load;
    Tex1 tex1;
    u64 tex0;
    u64 miptbp1;
    u64 miptbp2;
    u64 dirty;
};

extern TexOverride D_00624CC0;

extern "C" void func_0049CC48(TexRegs *t)
{
    TexOverride *o = &D_00624CC0;
    Spr *spr = (Spr *)spr_base();
    u64 tex0 = t->tex0;
    u64 tex1 = t->tex1;
    u64 clamp = t->clamp;
    u64 dirty = spr->dirty;

    if (o->enabled) {
        tex0 &= ~o->tex0Mask;
        tex0 |= spr->tex0 & o->tex0Mask;
        tex1 &= ~o->tex1Mask;
        tex1 |= spr->tex1.bits & o->tex1Mask;
        clamp &= ~o->clampMask;
        clamp |= spr->clamp & o->clampMask;
    }
    spr->clamp = clamp;
    spr->tex1.bits = tex1;
    spr->tex0 = tex0 & ~(7UL << 61);
    dirty |= 0x06800680;

    /* CLD: load the CLUT */
    if (tex0 >> 61) {
        /* CSA set: PSMT8 at CLUT offset 0 */
        if ((tex0 >> 56) & 0x1F) {
            tex0 &= not64((0x1FUL << 56) | (0x3FUL << 20));
            tex0 |= 0x13UL << 20;
        }
        spr->tex0Load = tex0;
        dirty |= 0x01000100;
    }

    /* MXL, kept in place: 4 per level */
    unsigned int mxl = tex1 & 0x1C;
    if (mxl) {
        int k = (tex1 >> 32) & 0xFFF;
        int l = (tex1 >> 19) & 3;
        k = (k << 20) >> 16;
        k += spr->lodBias << l;
        spr->tex1.f.k = k >> 4;
        dirty |= 0x08000800;
        spr->miptbp1 = t->miptbp1;
        if (mxl > 3 * 4) {
            spr->miptbp2 = t->miptbp2;
            dirty |= 0x10001000;
        }
    }
    spr->dirty = dirty;
}
