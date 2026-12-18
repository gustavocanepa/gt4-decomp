#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern "C" {
s32 RaceEntryCar__update(s32);                     /* extern */
s32 pglVariableColorOffset(f32, f32, f32, f32);          /* extern */
s32 func_004A74B4(s32);                         /* extern */

struct func_003D6930_arg0 {
    char pad0[0x44];
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
};

void func_003D6930(char *arg0) {
    RaceEntryCar__update(2);
    func_004A74B4((s32)(arg0 + 4));
    RaceEntryCar__update(0);
    pglVariableColorOffset(((struct func_003D6930_arg0 *)arg0)->unk44, ((struct func_003D6930_arg0 *)arg0)->unk48, ((struct func_003D6930_arg0 *)arg0)->unk4C, ((struct func_003D6930_arg0 *)arg0)->unk50);
}

}
