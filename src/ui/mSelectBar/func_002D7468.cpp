/* compiler: ee-gcc2.96-nogcse */
#include "selection_range.h"
struct SelectBarRangeOwner { char pad[0xBC]; SelectionRange r; char padD0[0x20]; signed char *disabled; };
extern "C" void func_002D73C8(SelectBarRangeOwner *, int, int) throw();
extern "C" void func_0057CE40(SelectionRange *, int);
extern "C" bool func_0057CF10(SelectionRange *, int);
extern "C" bool func_002D7468(SelectBarRangeOwner *self, int step) {
    SelectionRange *r = &self->r;
    int old = r->cur;
    bool result = func_0057CF10(r, step);
    signed char *disabled = self->disabled;
    if (disabled) {
        int index = r->cur;
        while (disabled[index]) {
            ++index;
            if (index >= r->max) {
                func_0057CE40(r, old);
                return false;
            }
        }
        func_0057CE40(r, index);
    }
    func_002D73C8(self, old, r->cur);
    return result;
}
