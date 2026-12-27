/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "file_key.h"

extern "C" int func_00448368(long long key);

/* Puts the file's settings in the key and picks a slot for it. The original does not initialise the
 * key: it reads the low word from the stack, sets bits 0..24 and leaves bits 25..31 as they were,
 * although they are part of the encoded name. func_001CD900 only reads the settings. */
extern "C" void func_001CFD50(void *self, Device *dev) {
    char *p = (char *)self + 0x68;
    FileKey key;
    FileKey::Settings &settings = key.settings;
    settings.field0 = func_00448368(*(long long *)(p + 8));
    settings.field9 = *(signed char *)(p + 0xD8);
    settings.field15 = *(unsigned char *)(p + 0xD9);
    settings.field23 = *(int *)(p + 0xE4) != 0;
    settings.field24 = *(int *)(p + 0xE0) != 0;
    func_001CD5F8(self, dev, &key);
}
