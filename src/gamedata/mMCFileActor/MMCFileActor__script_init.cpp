/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct Inner { char pad[0x7C]; s32 unk7C; };
extern "C" void mMCFileActorHandle__destroy(void *, int) throw();
extern "C" void mMCFileActor__initHandleFromCast(void *, s32) throw();
extern "C" void MFadeActor__script_init(s32, s32, s32, s32);
extern "C" void mWidgetHandle__destroy(void *, int);
extern "C" void mWidget__initHandleFromCast(void *, s32);

extern "C" void MMCFileActor__script_init(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Inner *buf0[4];
    s32 buf1[4];
    if (arg2 >= 2) {
        mMCFileActor__initHandleFromCast(buf0, arg1);
        s32 *p = buf1;
        mWidget__initHandleFromCast(p, arg3);
        buf0[0]->unk7C = *p;
        MFadeActor__script_init(arg0, arg1, arg2 - 1, arg3 + 4);
        mWidgetHandle__destroy(p, 2);
        mMCFileActorHandle__destroy(buf0, 2);
    }
}
