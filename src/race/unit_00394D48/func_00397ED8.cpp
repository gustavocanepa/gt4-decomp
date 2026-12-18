#include "types.h"

extern "C" void pglVariableColorOffset(f32 r, f32 g, f32 b, f32 a);
extern "C" void func_004A60E0(f32 r, f32 g, f32 b, f32 a);

extern "C" void func_00397ED8(void) {
    pglVariableColorOffset(0.0f, 0.0f, 0.0f, 0.0f);
    func_004A60E0(1.0f, 1.0f, 1.0f, 1.0f);
}
