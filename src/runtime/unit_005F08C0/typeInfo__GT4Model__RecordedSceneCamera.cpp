#include "types.h"

extern "C" void SceneCameraBase__tf();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FE20;

extern int D_0088F000;

extern "C" void *typeInfo__GT4Model__RecordedSceneCamera(void) {
    if (D_0088F000 == 0) {
        SceneCameraBase__tf();
        func_005BFB68(&D_0088F000, ((char *)"Q28GT4Model19RecordedSceneCamera"), &D_0088FE20);
    }
    return &D_0088F000;
}
