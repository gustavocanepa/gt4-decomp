/* Measures a text with the global text state: passes the text on to func_00490B38 and returns its width. The first
 * argument, the caller's font object, is not used. */
#include "text_state.h"

extern TextState *PDISTD__global_font_manager;

extern "C" f32 func_0044DFE8(void *, const char *text) {
    return func_00490B38(PDISTD__global_font_manager, text);
}
