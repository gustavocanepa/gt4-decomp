#include "view_access.h"

struct View_0021A7C8 { char pad[0x1C]; void *value; };

extern "C" void *func_0021A7C8(void *view) {
    return static_cast<View_0021A7C8 *>(view)->value;
}
