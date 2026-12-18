/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

struct VEntry { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj { char pad0[4]; VEntry *vtbl; };
struct Items { char pad0[0x14]; s32 *list; char pad1[8]; s32 count; };
struct Rhs { char pad0[0x30]; s32 *tab; };
struct Self { char pad0[0x24]; Rhs *rhs; s32 *out; Items *items; };

/* Layout backed by config/class_layout.json (mLogicalOr size 0x0C) and VM HThread:
 *   mLogicalOr: 0x00..0x07 base, 0x08 target jump offset
 *   VObj: vtable slot 11 (0x58 / 8) is boolean/truthiness evaluation
 */
static inline s32 vcall(void *o) {
    VObj *ob = (VObj *)o;
    VEntry *e = &ob->vtbl[11];
    return e->fn((char *)o + e->delta);
}

extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

extern "C" void mLogicalOr__execute(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 newVal;
    s32 oldVal;
    s32 *slot;
    Items *s2;
    Self *self = (Self *)arg1;
    Items *it = self->items;
    s32 idx = it->count - 1;
    it->count = idx;
    s32 *ep = it->list + idx;
    VObj *o = (VObj *)*ep;
    if (vcall(o) != 0) {
        Rhs *rh = self->rhs;
        s32 k = arg0[2];
        s32 *v;
        if (rh != 0) {
            v = rh->tab + k;
        } else {
            v = 0;
        }
        self->out = v;
        adhoc__boxInt(buf0, 1);
        s2 = self->items;
        slot = &s2->list[s2->count];
        if (slot != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *slot;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *slot = newVal;
        }
        s2->count = s2->count + 1;
        HInt__dtor(buf0, 2);
        return;
    }
    adhoc__boxInt(buf0, 0);
    s2 = self->items;
    slot = &s2->list[s2->count];
    if (slot != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *slot;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *slot = newVal;
    }
    s2->count = s2->count + 1;
    HInt__dtor(buf0, 2);
}
