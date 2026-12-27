/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Moves x on by `advance` and returns 1 while it stays below right - left - func_00490640(), or always when the text is
 * aligned; otherwise returns 0. Names are inferred. */
#include "text_state.h"

extern "C" f32 func_00490640(TextState *self);

extern "C" s32 func_00490660(TextState *self, f32 advance) {
    self->x = self->x + advance;
    if (self->aligned != 0) {
        return 1;
    }
    f32 tail = func_00490640(self);
    f32 limit = (self->right - self->left) - tail;
    if (self->x < limit) {
        return 1;
    }
    return 0;
}
