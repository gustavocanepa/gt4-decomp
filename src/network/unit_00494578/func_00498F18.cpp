/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Passes every animation track of the object to func_00498E48, which blends its two current key
 * images when the track has changed. */
#include "animation_tracks.h"

extern "C" void func_00498E48(Item *item);

inline void Table::refresh()
{
    if (entries == 0) return;
    for (int i = 0; i < count; i++)
        func_00498E48((Item *)entries + i);
}

extern "C" void func_00498F18(Obj *o)
{
    if (o->t) o->t->refresh();
}
