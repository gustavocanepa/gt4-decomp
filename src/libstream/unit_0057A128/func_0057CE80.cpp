#include "selection_range.h"
extern "C" bool func_0057CE78(SelectionRange *r, int index);
extern "C" bool func_0057CE80(SelectionRange *r) {
    if (r->repeat)
        return false;
    int cur = r->cur;
    if (r->min >= cur)
        return true;
    return !func_0057CE78(r, cur - 1);
}
