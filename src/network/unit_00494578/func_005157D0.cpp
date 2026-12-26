#include "sync_entry.h"
extern "C" int func_00535780(int);
extern "C" int func_00536CF8(void);
extern "C" int func_00536D38(void);

extern "C" int func_005157D0(int *out, int mode, int attr2, int delay, int filter, int interval, int attr3,
                             const void *data, const char *name, unsigned int layout) {
    int r = func_00535780(func_00536CF8());
    if (r == 0) {
        int t = D_0064B4B4->createEntry(out, mode, attr2, delay, filter, interval, attr3, data, name, layout);
        r = func_00535780(func_00536D38());
        if (r == 0) r = t;
    }
    return r;
}
