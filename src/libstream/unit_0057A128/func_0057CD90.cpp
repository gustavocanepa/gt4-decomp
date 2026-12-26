#include "selection_range.h"
extern "C" void func_0057CD48(SelectionRange *r);
extern "C" void func_0057CD90(SelectionRange *r, int min, int max) {
    if (max >= min) {
        r->min = min;
        r->max = max;
        func_0057CD48(r);
        return;
    }
    r->min = min;
    r->max = min;
    func_0057CD48(r);
}
