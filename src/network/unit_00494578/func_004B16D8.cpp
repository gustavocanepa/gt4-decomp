#include "types.h"

#include "disc_file_state.h"

extern "C" void func_004AD7A8(void) throw();
extern "C" void func_004B15B8(void) throw();

extern "C" void func_004B16D8(DiscFileState *arg0) {
    DiscFileState *s0 = arg0;
    func_004AD7A8();
    if (s0->b0 != 0) {
        func_004B15B8();
    }
}
