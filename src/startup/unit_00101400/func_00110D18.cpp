#include "types.h"

// Partial layouts recovered from the race-entry constructor and its callers.
struct LockState {
    char pad00[0x14];
    u8 locked;
};

struct EntryInformation {
    char pad00[0x166];
    u8 flag166;
};

struct RaceEntryCar {
    char pad00[0x20];
    EntryInformation information;
    char pad187[0x3468 - 0x187];
    LockState lockState;
};

struct EntryList {
    s32 count;
    char pad04[4];
    RaceEntryCar **cars;
};

struct Organization {
    char pad00[0x60];
    EntryList *entries;
};

extern "C" void func_00343420(LockState *state, int locked);

extern "C" void func_00110D18(Organization *organization)
{
    int count = organization->entries->count;
    int unlocked = 0;

    // Leave entry zero unchanged. Reload the entry after the state update.
    for (int i = 1; i < count; ++i) {
        func_00343420(&organization->entries->cars[i]->lockState, unlocked);
        u8 *flag = &organization->entries->cars[i]->information.flag166;
        *flag = unlocked;
    }
}
