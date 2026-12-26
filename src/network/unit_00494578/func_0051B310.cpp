#include "types.h"
#include "sync_entry.h"
extern int D_0064AE00;
extern u32 D_00863670[64];
extern "C" int func_0051B310(int *out, int a, int b, int d, int c, const SyncFieldOptions *data) {
    int total = 0;
    if (!out) return 0x17;
    if (b <= 0) return 0x17;
    if (c <= 0) return 0x17;
    int n = D_0064AE00;
    if (n >= 64) return 8;
    u32 count = D_0064B4B4->fieldCount;
    if (count >= 1024) return 8;
    for (int i = 0; i < n; ++i) {
        total += D_0064B4B4->fields[count - n + i].stride * D_0064B4B4->fields[count - n + i].count;
    }
    total += b * c;
    if ((u32)total >= 475) return 31;
    SyncField *e = &D_0064B4B4->fields[D_0064B4B4->fieldCount];
    if (!e) return 10;
    e->offset = a;
    e->stride = b;
    e->type = d;
    e->count = c;
    if (data) e->options = *data;
    D_00863670[D_0064AE00] = D_0064B4B4->fieldCount;
    *out = D_0064AE00;
    ++D_0064AE00;
    ++D_0064B4B4->fieldCount;
    return 0;
}
