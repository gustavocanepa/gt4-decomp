/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
#include "sync_entry.h"
struct Obj {
    char pad0[0x30C0];
    s32 u30C0;
    s32 flags[0x30];
    struct { char b[0x80]; } ents[1];
};
extern "C" s32 func_00515998(SyncEntry **, unsigned int);
extern "C" void func_00576100(void *);
extern "C" void func_00576140(void *);
extern "C" void *func_005A4724(void *, const void *, unsigned int);
extern "C" void func_004FAAF8(struct Obj *self, s32 idx, s32 key) {
    SyncEntry *item = 0;
    if (func_00515998(&item, key) == 0 && item != 0 && item->data != 0) {
        func_00576100(self);
        func_005A4724((void *)((idx << 7) + (s32)self + 0x3184), item->data, self->u30C0);
        *(s32 *)((idx << 2) + (s32)self + 0x30C4) = 1;
        func_00576140(self);
    }
}
