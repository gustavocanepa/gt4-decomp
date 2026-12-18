typedef int s32;

extern s32 ui__readWordAt0x10_00215B80(void);
extern s32 func_00214F80(s32 a);

s32 func_00216388(void) {
    return func_00214F80(ui__readWordAt0x10_00215B80());
}
