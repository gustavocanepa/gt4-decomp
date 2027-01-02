/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Restarts the animation tracks whose key matches (or every track when key < 0) and marks them as
 * changed. */
#include "animation_tracks.h"

extern "C" void func_00498DF8(Item *item);

inline void Table::restart(int key)
{
    if (entries == 0) return;
    for (int i = 0; i < count; i++) {
        if (key >= 0 && item(i)->key != key) continue;
        func_00498DF8((Item *)entries + i);
        item(i)->flag = 1;
    }
}

extern "C" void func_00499370(Obj *o, int key)
{
    if (o->t) o->t->restart(key);
}
