/* libio (GNU iostream library, gcc 2000-10-03 snapshot): an out-of-line (linkonce) copy of an inline function or member of libio's classes, from the block of such copies libio's objects brought (0x614068-0x616370, grouped by class around each class's type_info function).
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
#include "types.h"
struct runtime__writeByteAt0x1BLayout {
    char pad0[0x1B];
    s8 unk1B;
};

extern "C" void runtime__writeByteAt0x1B(struct runtime__writeByteAt0x1BLayout *object, s8 value) {
    object->unk1B = value;
}
