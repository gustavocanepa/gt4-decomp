#include "types.h"

extern "C" void typeInfo__PDISTD__FileObject();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D61A8;

extern int D_0088FF58;

extern "C" void *typeInfo__PDISTD__FileObjectDefault(void) {
    if (D_0088FF58 == 0) {
        typeInfo__PDISTD__FileObject();
        func_005BFB68(&D_0088FF58, ((char *)"Q26PDISTD17FileObjectDefault"), &D_006D61A8);
    }
    return &D_0088FF58;
}
