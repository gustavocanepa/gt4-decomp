#include "gt4/RaceEventQueue.h"
extern "C" void func_003B7470(void *arg0);
extern "C" void libstream__forwardToClearWordPairAt0x4And0x0(void);
extern "C" char RaceEventQueue__vtable[];

extern "C" void RaceEventQueue__structor_0(struct RaceEventQueue *arg0) {
    arg0->unk828 = RaceEventQueue__vtable;
    libstream__forwardToClearWordPairAt0x4And0x0();
    return func_003B7470(arg0);
}
