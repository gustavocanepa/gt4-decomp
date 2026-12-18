#include "types.h"

extern "C" void typeInfo__SDDRV__Sequencer();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6260;

extern int D_008A1A90;

extern "C" void *typeInfo__SDDRV__SeSequencer(void) {
    if (D_008A1A90 == 0) {
        typeInfo__SDDRV__Sequencer();
        func_005BFB68(&D_008A1A90, ((char *)"Q25SDDRV11SeSequencer"), &D_006D6260);
    }
    return &D_008A1A90;
}
