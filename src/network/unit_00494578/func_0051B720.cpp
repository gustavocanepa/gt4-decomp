#include "sync_entry.h"
extern "C" int func_0051B720(int *out, SyncFilter val) {
    if (out == 0) return 0x17;
    SyncState *m = D_0064B4B4;
    int c = m->filterCount;
    *out = c;
    SyncState *m2 = D_0064B4B4;
    m->filters[c] = val;
    m2->filterCount++;
    return 0;
}
