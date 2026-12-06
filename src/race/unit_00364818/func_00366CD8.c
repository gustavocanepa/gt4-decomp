#include "gt4/wheel_response.h"

void func_00366CD8(WheelResponseTable *arg0, PackedWheelResponse *arg1) {
    f32 temp_f0;

    arg0->base = (f32) ((f32) arg1->tail.coefficients[0] * 0x1.47ae140000000p-7f);
    temp_f0 = (f32) arg1->tail.coefficients[1] * 0x1.1c71c60000000p-2f;
    arg0->threshold = (f32) (temp_f0 / 0x1.8ffffe0000000p+5f);
    arg0->slope = (f32) (((f32) arg1->tail.coefficients[2] * 0x1.47ae140000000p-7f * 0x1.8ffffe0000000p+5f) / (0x1.bc71c40000000p+4f - temp_f0));
}
