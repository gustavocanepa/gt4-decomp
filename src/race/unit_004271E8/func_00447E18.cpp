#include "types.h"

extern "C" const char *func_00447E38(const char *name, void *unused);

extern "C" const char *func_00447E18(const char *arg0) {
    char local[0x10];
    return func_00447E38(arg0, &local);
}
