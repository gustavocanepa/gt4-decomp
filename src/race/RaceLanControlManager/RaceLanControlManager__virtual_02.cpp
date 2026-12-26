#include "types.h"
#include "gt4/RaceLanControlManager.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

struct RaceLanBattle;
extern "C" void func_00337980(RaceLanBattle *);
struct Server;
extern "C" void func_0055FBA8(Server *);

extern "C" void RaceLanControlManager__virtual_02(RaceLanControlManager *arg0) {
    func_00337980((RaceLanBattle *)arg0->unk64);
    func_0055FBA8((Server *)arg0);
}
