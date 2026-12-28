#include "sync_entry.h"

extern "C" int func_005165B0(SyncStartConfig *);
extern "C" int func_00516548(SyncStartConfig *input,SyncStartResult *out) {
    if (!out) return 0x17;
    out->status = 0x1E;
    out->kind = 1;
    if (!input) {
        out->status = 0x17;
        return 0x17;
    }
    if (!input->valid) return 0x26;
    int r = func_005165B0(input);
    out->status = r;
    return r;
}
