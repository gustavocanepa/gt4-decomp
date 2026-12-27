#include "file_key.h"

/* Whether the key in the file's name has the given settings; a negative entry matches anything. */
extern "C" int func_001CD900(void *self, int *pat)
{
    FileKey key = func_001CD840(self);
    int r = 0;
    if ((pat[0] < 0 || pat[0] == key.settings.getField0()) &&
        (pat[1] < 0 || pat[1] == key.settings.getField9()) &&
        (pat[2] < 0 || pat[2] == key.settings.getField15()) &&
        (pat[3] < 0 || pat[3] == key.settings.getField24())) {
        r = 1;
    }
    return r;
}
