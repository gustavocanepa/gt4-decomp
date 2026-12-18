#include "types.h"

struct Buf0013FF38 {
    void *unk0;
    char pad[0xC];
};

extern "C" void mCarGarage__initHandleFromCast(struct Buf0013FF38 *arg0);
extern "C" s32 gamedata__readWordAt0x14_00147D80(void *arg0);
extern "C" void func_00441350(s32 arg0);
extern "C" void mCarGarageHandle__destroy(struct Buf0013FF38 *arg0, s32 arg1);

extern "C" void MCarGarage__endSetting(void)
{
    struct Buf0013FF38 buf;

    mCarGarage__initHandleFromCast(&buf);
    func_00441350(gamedata__readWordAt0x14_00147D80(buf.unk0));
    mCarGarageHandle__destroy(&buf, 2);
}
