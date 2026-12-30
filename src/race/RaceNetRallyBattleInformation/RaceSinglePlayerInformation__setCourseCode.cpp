#include "specdb_key.h"

extern "C" void RaceSinglePlayerInformation__setCourseCode(void *self, long long key)
{
    SPEC_DATABASE__RaceSpec__setCourse(self, key);
}
