#include "specdb_key.h"
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_006235A8[];
s32 func_00447DA0(const char *arg0) {
    return ~func_00443E00(D_006235A8, arg0, 0x26) != 0;
}
