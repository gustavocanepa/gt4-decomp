#include "types.h"
#include "gt4/RaceLanControlManager.h"

struct RaceLanBattle;
extern "C" void func_00337FB8(RaceLanBattle *);
extern "C" void func_00338088(RaceLanBattle *, s32);

/* unk64 holds the RaceLanBattle and unk50 the frame number. While unk68 is set, a frame is sent only
 * when the count at unk6C runs out; the other frames take the number back by one. */
extern "C" void RaceLanControlManager__virtual_06(RaceLanControlManager *self) {
    func_00337FB8((RaceLanBattle *)self->unk64);
    if (self->unk68 != 0) {
        s32 left = self->unk6C - 1;
        self->unk6C = left;
        if (left != -1) {
            self->unk50 = self->unk50 - 1;
            return;
        }
        self->unk6C = 1;
    }
    func_00338088((RaceLanBattle *)self->unk64, self->unk50);
}
