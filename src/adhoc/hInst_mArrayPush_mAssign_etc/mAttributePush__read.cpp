#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern Rep D_00659FA8;
extern "C" char * func_005C2560(Rep *);
extern "C" void func_002FFA40(void *, void *);
extern "C" s32 HSymID__GetID(void *);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

/* Layout backed by config/class_layout.json (size 0xC, 12 bytes) and config/class_fields.json:
 *   0x00: ref_count
 *   0x04: vtable (mAttributePush)
 *   0x08: sym_id / symbol ID
 */
struct mAttributePushLayout {
    void *ref_count;
    void *vtable;
    s32 sym_id;
};

extern "C" void mAttributePush__read(mAttributePushLayout *self, void *arg1) {
    Str s0;
    s32 buf1[4];
    s32 *v_s1 = &self->sym_id;
    s32 *p_s0;
    s32 t1;
    {
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        s0.p = d;
    }
    func_002FFA40(arg1, &s0);
    p_s0 = buf1;
    t1 = HSymID__GetID(&s0);
    *p_s0 = t1;
    if (v_s1 != p_s0) {
        *v_s1 = t1;
    }
    str_release(&s0);
}
