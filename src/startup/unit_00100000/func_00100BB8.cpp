#include "types.h"

struct Mgr {
    char lock[0x6C];
    char list[0x30];
    s32 value;
    s32 dirty;
};

extern Mgr D_006D6708;
extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);
extern "C" void func_00574E78(void *);

extern "C" void func_00100BB8(s32 value) {
    Mgr *m = &D_006D6708;
    acquireLock(m);
    func_00574E78(m->list);
    m->value = value;
    m->dirty = 1;
    releaseLock(m);
}
