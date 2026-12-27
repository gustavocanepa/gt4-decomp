#include "types.h"
#include "file_key.h"

struct Key_001D1478 {
    u64 id : 56;
    u64 kind : 8;
};

extern "C" unsigned char func_001CD860(void *src);

extern "C" void func_001D1478(Key_001D1478 *key, char *src) {
    key->id = func_001CD840(src).value;
    key->kind = func_001CD860(src + 0x24);
}
