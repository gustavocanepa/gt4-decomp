typedef int s32;

extern s32 gamedata__readWordAt0x14_00147D80(void);
extern s32 func_0013F528(s32 a);

s32 func_00146780(void) {
    return func_0013F528(gamedata__readWordAt0x14_00147D80());
}
