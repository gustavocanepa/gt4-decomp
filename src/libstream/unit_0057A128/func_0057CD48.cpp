/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "selection_range.h"
extern "C" void func_0057CD48(SelectionRange *r) {
    if (r->min == r->max) {
        r->cur = r->max;
    } else if (r->cur < r->min) {
        r->cur = r->min;
    } else if (r->cur >= r->max) {
        r->cur = r->max - 1;
    }
}
