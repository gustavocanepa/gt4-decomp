#include "specdb_key.h"
extern char D_006235A8[];

extern "C" int func_004471E0(void *self, const char *key) {
    SpecDbKey id = func_00443E00(D_006235A8, key, 0x22);
    if (id == -1)
        return 0;
    return SPEC_DATABASE__RaceSpec__setCourse(self, id);
}
