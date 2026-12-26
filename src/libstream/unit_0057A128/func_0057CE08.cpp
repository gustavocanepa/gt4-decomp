#include "types.h"

#include "selection_range.h"

extern "C" void func_0057CD48(SelectionRange *r);

extern "C" void func_0057CE08(SelectionRange *arg0, s32 arg1) {
    s32 next = arg1 - 1;
    s32 lt;

    arg0->max = arg1;
    lt = arg0->min < arg1;
    if (lt == 0) {
        arg0->min = next;
    }
    func_0057CD48(arg0);
}
