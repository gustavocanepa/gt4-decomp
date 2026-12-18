/* libio (GNU iostream library, gcc 2000-10-03 snapshot): an out-of-line (linkonce) copy of an inline function or member of libio's classes, from the block of such copies libio's objects brought (0x614068-0x616370, grouped by class around each class's type_info function).
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
#include "types.h"
struct runtime__readDoublewordAt0x10Layout {
    char pad0[0x10];
    s64 unk10;
};

extern "C" s64 runtime__readDoublewordAt0x10(struct runtime__readDoublewordAt0x10Layout *object) {
    return object->unk10;
}
