#include "types.h"

struct VEntry { s16 delta; s16 index; void (*fn)(void *); };
struct VObj { s32 m0; VEntry *vtbl; };
struct Guard { VObj *p; s32 pad[3]; };
extern "C" void hFileIO__initHandleFromCast(Guard *);
extern "C" void hFileIOHandle__destroy(Guard *, s32);

/* Layout backed by include/gt4/hFileIO.h:
 *   VObj: vtable slot 54 (0x1B0 / 8) is close()
 */
extern "C" void FileIO__close(void) {
    Guard g;
    hFileIO__initHandleFromCast(&g);
    {
        VObj *o = g.p;
        VEntry *e = &o->vtbl[54];
        e->fn((char *)o + e->delta);
    }
    hFileIOHandle__destroy(&g, 2);
}
