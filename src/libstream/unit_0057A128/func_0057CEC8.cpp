#include "selection_range.h"
extern "C" bool func_0057CE78(SelectionRange *r, int index);
extern "C" bool func_0057CEC8(SelectionRange *r) {
    if (r->repeat)
        return false;
    int next = r->cur + 1;
    if (next >= r->max)
        return true;
    return !func_0057CE78(r, next);
}
