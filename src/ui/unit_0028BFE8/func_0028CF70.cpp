#include "types.h"

struct Str { char *p; char pad[0xC]; };

extern char D_0069B040[];

extern "C" void func_004AE230(void *a, char *b, s32 c);
extern "C" void hArrayHandle__destroy(void *a, s32 b);
extern "C" void *HArray__operator_index(void *a, s32 b);
extern "C" void hInt__initHandleFromCast(void *a, void *b);
extern "C" s32 adhoc__readWordAt0x10_002FE250(void *a);
extern "C" void HInt__dtor(void *a, s32 b);
extern "C" s32 adhoc__return1_0032EE60(void *a, s32 b, void *c, s32 d, s32 e, s32 f);
extern "C" void free(s32 a);

extern "C" s32 func_0028CF70(char *arg0, void **arg1, void *arg2, s32 arg3, s32 arg4) {
    s32 tab[8];
    char arr[8];
    Str s;
    char *str;
    s32 val;
    s32 i;
    s32 res;

    char *p = (char *)*arg1;
    s32 len = *(s32 *)(p - 0x10);
    if (len == 0) {
        str = D_0069B040;
    } else {
        p[len] = 0;
        str = (char *)*arg1;
    }
    func_004AE230(tab, str, 1);
    val = tab[4];
    if (tab[0] != 0) {
        hArrayHandle__destroy(arg2, 2);
        return 0;
    }
    i = 0;
    char *pa = arr;
    Str *ps = &s;
    for (; i < 8; i++) {
        hInt__initHandleFromCast(ps, HArray__operator_index(arg2, i));
        pa[i] = adhoc__readWordAt0x10_002FE250(ps->p);
        HInt__dtor(ps, 2);
    }
    res = adhoc__return1_0032EE60(arg0 + 0x10, val, pa, arg3, arg4, *(s32 *)(arg0 + 0x34));
    free(val);
    hArrayHandle__destroy(arg2, 2);
    return res;
}
