#include "types.h"

struct Key_001D1478 {
    u64 id : 56;
    u64 kind : 8;
};

extern "C" u64 media__adjustArg0By0x24ToAdjustArg0By0xD(void *src);
extern "C" unsigned char func_001CD860(void *src);

extern "C" void func_001D1478(Key_001D1478 *key, char *src) {
    key->id = media__adjustArg0By0x24ToAdjustArg0By0xD(src);
    key->kind = func_001CD860(src + 0x24);
}
