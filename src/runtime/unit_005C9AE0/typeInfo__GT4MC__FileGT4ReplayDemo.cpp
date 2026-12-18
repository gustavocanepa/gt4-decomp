#include "types.h"

extern "C" void typeInfo__GT4MC__FileGT4ReplayFull();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088DEA0;

extern int D_0088DFA0;

extern "C" void *typeInfo__GT4MC__FileGT4ReplayDemo(void) {
    if (D_0088DFA0 == 0) {
        typeInfo__GT4MC__FileGT4ReplayFull();
        func_005BFB68(&D_0088DFA0, ((char *)"Q25GT4MC17FileGT4ReplayDemo"), &D_0088DEA0);
    }
    return &D_0088DFA0;
}
