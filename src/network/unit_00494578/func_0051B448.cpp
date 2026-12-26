#include "sync_entry.h"
extern "C" void func_0051B448(SyncRecord *out, SyncRecord *tab, int base) {
 if (out && tab) {
  int i = 0;
  if (tab->count > 0) {
   do {
    SyncField *e = tab->fields[i];
    int type = e->type;
    if (type >= 16) {
     if (out->count >= 64) break;
     func_0051B448(out, &D_0064B4B4->records[type - 16], base + e->offset);
    } else {
     out->offsets[out->count] = base + e->offset;
     int n = out->count;
     out->count = n + 1;
     out->fields[n] = e;
    }
    ++i;
   } while (i < tab->count);
  }
 }
}
