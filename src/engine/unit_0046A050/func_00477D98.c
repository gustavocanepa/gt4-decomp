#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 func_0047BA10(void *);                      /* extern */
s32 engine__adjustArg0By0x4(s32);                         /* extern */

struct func_00477D98_arg0 {
    s32 unk0;
    s32 unk4;
};

void func_00477D98(void *arg0) {
    s32 temp_v1;

    temp_v1 = ((struct func_00477D98_arg0 *)arg0)->unk0;
    switch (temp_v1) {                              /* irregular */
    case 7:
        engine__adjustArg0By0x4(((struct func_00477D98_arg0 *)arg0)->unk4);
        return;
    case 10:
        func_0047BA10(arg0 + 4);
        return;
    }
}
