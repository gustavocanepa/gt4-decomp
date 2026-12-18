#include "types.h"

extern "C" s32 race__passAddress0x621F58AsArg0(void);
extern "C" void free(s32 arg0);
extern "C" void func_003ED710(void *arg0);

extern char D_00621F78[];
extern s32 D_00621F74;

extern "C" void func_003ED998(void) {
    free(race__passAddress0x621F58AsArg0());
    func_003ED710(D_00621F78);
    D_00621F74 = 0;
}
