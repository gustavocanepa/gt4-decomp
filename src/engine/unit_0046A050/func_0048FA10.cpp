#include "types.h"

extern s32 PDISTD__global_font_manager;
extern s32 D_00624984;

extern "C" void func_00490148(s32 arg0);
extern "C" void engine__clearWordAt0xC(s32 arg0);

extern "C" void func_0048FA10(void) {
    func_00490148(PDISTD__global_font_manager);
    engine__clearWordAt0xC(D_00624984);
}
