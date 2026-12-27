#include "types.h"

union Entry {
    struct {
        u64 value : 56;
    } v;
    struct {
        char pad[7];
        s8 kind;
    } k;
};

struct Table {
    Entry entries[400];
    int count;
};

extern "C" void func_001CD8A0(long key, int kind, char *out);

/* Writes the file name of entry i to out, and returns out, or 0 when there is no such entry. */
extern "C" void *func_001D1340(Table *t, int i, char *out) {
    if (i < 0 || i >= t->count)
        return 0;
    func_001CD8A0(t->entries[i].v.value, t->entries[i].k.kind, out);
    return out;
}
