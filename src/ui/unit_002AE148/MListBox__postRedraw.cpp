#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mListBox__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void ui__setWordAt0x150To1(s32 arg0);
extern "C" void mListBoxHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MListBox__postRedraw(void) {
    struct Buf00109C40 buf;

    mListBox__initHandleFromCast(&buf);
    ui__setWordAt0x150To1(buf.unk0);
    mListBoxHandle__destroy(&buf, 2);
}
