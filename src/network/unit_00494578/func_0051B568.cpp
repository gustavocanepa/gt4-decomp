#include "sync_entry.h"
extern int D_0064AE00;
extern int D_00863670[];
extern "C" char *func_005A6AB0(void *, const char *, unsigned) throw();
extern "C" void func_0051B448(SyncRecord *, SyncRecord *, int) throw();

extern "C" int func_0051B568(unsigned int *out, const char *a1, int a2) {
    int i = 0;
    if (out == 0) return 0x17;
    if (a1 == 0) return 0x17;
    if (a2 <= 0) return 0x17;
    unsigned int cur = D_0064B4B4->recordCount;
    if (cur >= 0x10) return 8;
    SyncRecord *slot = &D_0064B4B4->records[cur];
    if (slot == 0) return 0xA;
    {
        slot->size = a2;
        slot->count = 0;
        func_005A6AB0(slot->name, a1, 0x20);
        if (D_0064AE00 > 0) {
            int *ip = D_00863670;
            do {
                if (slot->count >= 0x40) return 8;
                SyncField *it = &D_0064B4B4->fields[*ip];
                ip++;
                if (it != 0) {
                    int k = it->type;
                    if (k >= 0x10) {
                        func_0051B448(slot, &D_0064B4B4->records[k - 16], it->offset);
                    } else {
                        slot->offsets[slot->count] = it->offset;
                        int n = slot->count;
                        slot->count = n + 1;
                        slot->fields[n] = it;
                    }
                }
                i++;
            } while (i < D_0064AE00);
        }
        *out = D_0064B4B4->recordCount;
        D_0064B4B4->recordCount = D_0064B4B4->recordCount + 1;
        return 0;
    }
}
