#include "race/concourse_lighting.h"

extern "C" void ConcourseLighting__Unit__clear(LightUnit *unit);

extern "C" void ConcourseLighting__clear(ConcourseLighting *self) {
    s32 i;
    self->lightA = 1.0f;
    self->lightB = 1.0f;
    self->count = 0;
    for (i = 0; i < 4; i++) {
        ConcourseLighting__Unit__clear(&self->units[i]);
    }
}
