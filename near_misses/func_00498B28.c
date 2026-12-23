/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING under the project rules: the exact bytes come only from the do { } while (0)
 * RELOC/RELOC_NZ wrappers below, a steering form near_misses/README.md does not accept.
 * Not part of the build. Removed from src/ on the owner's ruling of 2026-12-20.
 * Natural form (plain expression/if macros): 25 of 93 instructions differ. */
typedef unsigned short u16;
typedef unsigned int u32;

struct Anim;
struct Ent { u32 ptr; int a, b; };
struct Tab { u16 count; short pad; int p4, p8; u32 ptrs; };
struct Model { int f0; u32 self; u32 p8; char padC[0xA]; u16 count; u32 p18; u32 ents; u32 list; u32 anim; u32 tab; };

void func_00499418(struct Anim *a, int base);

#define RELOC(x, base) do { (x) += (base); } while (0)
#define RELOC_NZ(x, base) do { if (x) (x) += (base); } while (0)

struct Model *func_00498B28(struct Model *m)
{
    int base = (int)m - m->self;
    int i, j;
    if (base == 0)
        return m;
    m->self = (u32)m;
    RELOC_NZ(m->p8, base);
    RELOC_NZ(m->p18, base);
    if (m->ents) {
        RELOC(m->ents, base);
        for (i = 0; i < m->count; i++)
            RELOC(((struct Ent *)(i * sizeof(struct Ent) + m->ents))->ptr, base);
    }
    if (m->list) {
        u32 *l;
        int n;
        RELOC(m->list, base);
        l = (u32 *)m->list;
        n = *l++;
        while (n--) {
            RELOC_NZ(*l, base);
            l++;
        }
    }
    if (m->anim) {
        RELOC(m->anim, base);
        func_00499418((struct Anim *)m->anim, base);
    }
    {
        struct Tab *t = (struct Tab *)m->tab;
        if (t) {
            RELOC(m->tab, base);
            if (t->ptrs) {
                RELOC(t->ptrs, base);
                for (j = 0; j < t->count; j++)
                    RELOC_NZ(((u32 *)t->ptrs)[j], base);
            }
        }
    }
    return m;
}
