#include "specdb_key.h"
#include "types.h"
extern char D_006235A8[];
s32 SPEC_DATABASE__DatabaseStorage__IsExistID(void *a, s64 key);
s32 SPEC_DATABASE__RaceSpec__setCourse(void *arg0, SpecDbKey arg1) {
    if (SPEC_DATABASE__DatabaseStorage__IsExistID(D_006235A8, arg1) == 0) return 0;
    *(s64 *)((char *)arg0 + 0xA0) = arg1;
    return 1;
}
