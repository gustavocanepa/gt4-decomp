#include "types.h"
#include "file_key.h"

class Device;

/* GT4MC file whose key is random apart from the slot number and one flag. */
struct S0478 {
    char pad0[0x144];
    s32 f144;
};

extern "C" s32 func_00579358(void);
extern "C" s32 func_001CD5F8(S0478 *self, Device *dev, FileKey *out);

/* Draws a random key, records in bit 0 whether the word at +0x144 is set, and lets func_001CD5F8
 * pick the slot number and name the file. */
extern "C" void func_001D0478(S0478 *self, Device *dev) {
    FileKey key;
    key.value = (s64)func_00579358() << 32;
    key.value |= (u32)func_00579358();
    key.part.slot = 0;
    key.part.flag = self->f144 != 0;
    func_001CD5F8(self, dev, &key);
}
