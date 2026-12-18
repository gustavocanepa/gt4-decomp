#include "types.h"

struct __attribute__((aligned(8))) S { char pad[0xAB0]; s64 unkAB0; };

extern "C" void RaceLanBattleInformation__writeDoublewordAt0xAB0(S *object, s64 value) {
    object->unkAB0 = value;
}
