/* GCC runtime (gcc 2000-10-03 snapshot, libgcc.a): an out-of-line (linkonce) copy of a member of the C++ runtime's classes (type_info and its __*_type_info subclasses, exception, bad_alloc, bad_cast, bad_typeid, bad_exception: cp/tinfo.h, typeinfo, exception, new), from the block the runtime's objects brought (0x616370-0x616f24).
 * licence: gcc-runtime (GPL with the GCC runtime exception, see THIRD_PARTY.md) */
#include "types.h"
struct runtime__readWordAt0x0_006163C8Layout {
    s32 unk0;
};

extern "C" s32 runtime__readWordAt0x0_006163C8(struct runtime__readWordAt0x0_006163C8Layout *object) {
    return object->unk0;
}
