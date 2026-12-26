#include "conversion_candidate.h"

extern "C" int func_004C9580(unsigned *allowed, int position);

extern "C" int func_004C2758(int kind, int length, unsigned *allowed, Entry *entry) {
    int position;
    short rank;
    switch (kind) {
    case 0: case 1: case 2:
        position = 8;
        rank = -100;
        break;
    case 20:
        position = 10;
        rank = 0;
        break;
    case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        position = 1;
        rank = 0;
        break;
    case 17:
        position = 8;
        rank = 0;
        break;
    case 18:
        position = 0x12B;
        rank = 0;
        break;
    default:
        return 0;
    }
    if (func_004C9580(allowed, position) != 1)
        return 0;
    entry->flags = ENTRY_GENERATED;
    if (length)
        entry->payload.generated.rank = rank;
    else
        entry->payload.generated.rank = 0;
    entry->payload.generated.length = length;
    entry->payload.generated.kind = kind;
    return 1;
}
