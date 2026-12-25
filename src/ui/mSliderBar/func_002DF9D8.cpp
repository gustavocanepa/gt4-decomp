#include "selection_range.h"
struct SliderRangeOwner { char pad0[0xCC]; SelectionRange range; };
extern "C" bool func_0057CF10(SelectionRange *, int);
extern "C" bool func_002DF9D8(SliderRangeOwner *self, int step) {
    return func_0057CF10(&self->range, step);
}
