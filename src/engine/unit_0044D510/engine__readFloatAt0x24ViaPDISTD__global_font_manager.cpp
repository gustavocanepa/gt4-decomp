#include "types.h"

struct S_00624980 {
    char pad[0x24];
    f32 unk24;
};

extern S_00624980 *PDISTD__global_font_manager;

extern "C" f32 engine__readFloatAt0x24ViaPDISTD__global_font_manager(void) {
    return PDISTD__global_font_manager->unk24;
}
