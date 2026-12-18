#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

/* Layout backed by GCC 2.96 libstdc++ std::basic_string (bastring.h):
 *   Rep header precedes data pointer: Rep *rep() const { return (Rep *)p - 1; }
 *   size() is rep()->len at offset -0x10.
 */
struct String {
    char *p;
    char pad[0xC];
    Rep *rep() const { return (Rep *)p - 1; }
};

struct S00659988 {
    const char *name;
};

struct VEntry_18 { s16 delta; s16 index; void (*fn)(void *, void *); };
struct VObj_18 { char pad0[4]; VEntry_18 *vtbl; };
static inline void vcall_18_ret(void *ret, VObj_18 *o) {
    VEntry_18 *e = o->vtbl + 3;  /* slot 3: offset 0x18 */
    e->fn(ret, (char *)o + e->delta);
}
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

static inline void str_release(String *s) {
    Rep *q = s->rep();
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void string__get_size(s32 *arg0, VObj_18 **arg1) {
    s32 buf0[4];
    String s1;
    String *p_s2 = &s1;
    s32 newVal;
    s32 oldVal;
    vcall_18_ret(p_s2, *arg1);
    adhoc__boxInt(buf0, p_s2->rep()->len);
    if (arg0 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(buf0, 0x2);
    str_release(p_s2);
}
