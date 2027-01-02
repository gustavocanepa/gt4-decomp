/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Undoes one stop of the animation tracks whose key matches (or of every track when key < 0): the
 * stop count that func_00498F88 raises at a key with a negative length goes down by one. Does
 * nothing when the object has no track table or the table is empty. */
#include "animation_tracks.h"

inline void Table::resume(int key)
{
    if (entries == 0) return;
    for (int i = 0; i < count; i++) {
        if (key >= 0 && item(i)->key != key) continue;
        item(i)->stop--;
    }
}

extern "C" void func_004992F8(Obj *o, int key)
{
    if (o->t) o->t->resume(key);
}
