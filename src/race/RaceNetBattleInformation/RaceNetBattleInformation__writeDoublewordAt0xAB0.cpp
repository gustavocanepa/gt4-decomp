#include "types.h"

struct S { char pad[0xAB0]; s64 unkAB0; };

extern "C" void RaceNetBattleInformation__writeDoublewordAt0xAB0(S *object, s64 value) {
    object->unkAB0 = value;
}
