#include "view_access.h"

struct View_0021A798 { char pad[0x10]; void *value; };

extern "C" void *func_0021A798(void *view) throw() {
    return static_cast<View_0021A798 *>(view)->value;
}
