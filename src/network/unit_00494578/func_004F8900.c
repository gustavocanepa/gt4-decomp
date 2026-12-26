#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

struct func_004F8900_arg0 {
    char pad0[0x184];
    s32 error;
};

void func_004F8900(void *context, s32 error) {
    struct func_004F8900_arg0 *arg0 = (struct func_004F8900_arg0 *)context;
    func_004F8790(arg0);
    arg0->error = error;
}
