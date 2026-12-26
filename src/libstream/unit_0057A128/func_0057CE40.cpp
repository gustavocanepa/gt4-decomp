#include "selection_range.h"
extern "C" void func_0057CD48(SelectionRange *r);
extern "C" void func_0057CE40(SelectionRange *r, int cur) {
    r->cur = cur;
    func_0057CD48(r);
}
