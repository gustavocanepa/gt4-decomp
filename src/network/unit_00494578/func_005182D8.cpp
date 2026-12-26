/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "sync_entry.h"
extern SyncRecord D_0085C330[16];
extern "C" int func_00517CE0(SyncField *, char *, char *) throw();
extern "C" int func_005182D8(SyncEntry *o, int arg, unsigned char idx) {
    if (!o) return 0;
    SyncRecord *r = &D_0085C330[o->layout];
    if (!r) return 0;
    SyncField *d = r->fields[idx];
    if (!d) return 0;
    int off = r->offsets[idx];
    char *p = o->data + off;
    if (!p) return 0;
    char *q = o->previous + off;
    if (!q) return 0;
    if (d->options.mode == 5) {
        SyncFieldChange a;
        a.id = arg; a.field = idx; a.data = p; a.stride = d->stride; a.previous = q; a.count = d->count;
        if (d->options.condition.changed) return d->options.condition.changed(&a);
        return 0;
    }
    for (int i=0; i<d->count; i++) {
        if (func_00517CE0(d, p, q)) return 1;
        p += d->stride;
        q += d->stride;
    }
    return 0;
}
