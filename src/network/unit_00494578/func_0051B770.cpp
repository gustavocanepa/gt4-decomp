#include "sync_entry.h"

extern "C" int func_0051B770(unsigned int i, SyncLayoutCallback a, SyncLayoutChangeCallback b, SyncLayoutCallback c) {
    if (i >= 16) return 23;
    D_0064B4B4->onEntryCreated[i] = a;
    D_0064B4B4->onEntryChanged[i] = b;
    D_0064B4B4->onEntryRemoved[i] = c;
    return 0;
}
