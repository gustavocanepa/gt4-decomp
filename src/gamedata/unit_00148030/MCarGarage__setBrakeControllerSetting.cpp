#include "types.h"

class hObject {
public:
    s32 ref;
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual s32 getInt();
};

extern "C" void mCarGarage__initHandleFromCast(void *);
extern "C" s32 gamedata__readWordAt0x14_00147D80(s32);
extern "C" void mCarGarageHandle__destroy(void *, s32);
extern "C" void race__writeByteAt0x137ByIndexAt0x490(s32, s32);
extern "C" void race__writeByteAt0x138ByIndexAt0x490(s32, s32);

extern "C" void MCarGarage__setBrakeControllerSetting(s32 *arg0, void *arg1, s32 arg2, hObject **arg3) {
    s32 buf[4];
    s32 garage;
    s32 value;
    s32 kind;

    mCarGarage__initHandleFromCast(buf);
    garage = gamedata__readWordAt0x14_00147D80(buf[0]);
    mCarGarageHandle__destroy(buf, 2);
    value = arg3[1]->getInt();
    kind = arg3[0]->getInt();
    switch (kind) {
    case 0:
        race__writeByteAt0x137ByIndexAt0x490(garage, value);
        break;
    case 1:
        race__writeByteAt0x138ByIndexAt0x490(garage, value);
        break;
    }
}
