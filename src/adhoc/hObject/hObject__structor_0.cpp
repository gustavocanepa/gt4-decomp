#include "gt4/hObject.h"
extern "C" void *RefCounter__initWordAt0x0AndPointerAt0x4_00328420(void *arg0);
extern "C" char hObject__vtable[];

extern "C" void hObject__structor_0(struct hObject *arg0)
{
    RefCounter__initWordAt0x0AndPointerAt0x4_00328420(arg0);
    arg0->unkC = 0;
    arg0->unk8 = 0;
    arg0->unk4 = hObject__vtable;
}
