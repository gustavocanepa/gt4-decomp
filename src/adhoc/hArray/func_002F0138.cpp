#include "types.h"

struct VE {
    s16 delta;
    s16 index;
    void *fn;
};

extern "C" void RefHandle__copyRetained_00309360(void *h, s32 val);
extern "C" void RefHandle__destroy_00309378(void *h, s32 flags);

/* Layout backed by include/gt4/hArray.h and config/class_layout.json:
 *   hArrayHeader: 0x00 ref_count, 0x04 vtable
 *   vtable slot 14 (0x70 / 8): get element at index
 *   vtable slot 15 (0x78 / 8): set element at index
 */
struct hArrayHeader {
    void *ref_count;
    VE *vtbl;
};

static inline s32 get70(void *o, s32 n) {
    hArrayHeader *arr = (hArrayHeader *)o;
    VE *e = &arr->vtbl[14];
    return ((s32 (*)(void *, s32))e->fn)((char *)o + e->delta, n);
}

static inline void set78(void *o, s32 a, s32 b) {
    hArrayHeader *arr = (hArrayHeader *)o;
    VE *e = &arr->vtbl[15];
    ((void (*)(void *, s32, s32))e->fn)((char *)o + e->delta, a, b);
}

extern "C" void func_002F0138(void *arg0, s32 arg1, s32 arg2) {
    s32 tmp[4];

    if (arg1 < arg2) {
        s32 i = arg1;
        RefHandle__copyRetained_00309360(tmp, get70(arg0, arg1));
        do {
            s32 n = i + 1;
            s32 v = get70(arg0, n);
            set78(arg0, i, v);
            i = n;
        } while (i < arg2);
        set78(arg0, arg2, (s32)tmp);
        RefHandle__destroy_00309378(tmp, 2);
    }
    if (arg2 < arg1) {
        s32 i;
        RefHandle__copyRetained_00309360(tmp, get70(arg0, arg1));
        i = arg1;
        do {
            s32 n = i - 1;
            s32 v = get70(arg0, n);
            set78(arg0, i, v);
            i = n;
        } while (arg2 < i);
        set78(arg0, arg2, (s32)tmp);
        RefHandle__destroy_00309378(tmp, 2);
    }
}
