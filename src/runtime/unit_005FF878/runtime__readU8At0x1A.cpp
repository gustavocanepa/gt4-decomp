/* libio (GNU iostream library, gcc 2000-10-03 snapshot): an out-of-line (linkonce) copy of an inline function or member of libio's classes, from the block of such copies libio's objects brought (0x614068-0x616370, grouped by class around each class's type_info function).
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
#include "types.h"
struct runtime__readU8At0x1ALayout {
    char pad0[0x1A];
    u8 unk1A;
};

extern "C" u8 runtime__readU8At0x1A(struct runtime__readU8At0x1ALayout *object) {
    return object->unk1A;
}
