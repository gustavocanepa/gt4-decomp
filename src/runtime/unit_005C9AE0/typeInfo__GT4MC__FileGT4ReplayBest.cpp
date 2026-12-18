#include "types.h"

extern "C" void typeInfo__GT4MC__FileGT4Replay();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088DEF0;

extern int D_0088DED0;

extern "C" void *typeInfo__GT4MC__FileGT4ReplayBest(void) {
    if (D_0088DED0 == 0) {
        typeInfo__GT4MC__FileGT4Replay();
        func_005BFB68(&D_0088DED0, ((char *)"Q25GT4MC17FileGT4ReplayBest"), &D_0088DEF0);
    }
    return &D_0088DED0;
}
