/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"

struct Tex0 {
    u64 tbp0 : 14;
    u64 tbw : 6;
    u64 psm : 6;
    u64 tw : 4;
    u64 th : 4;
    u64 rest : 30;
};

struct Image {
    char pad[0x18];
    Tex0 *tex0;
};

struct Surface;

extern "C" void func_001055C0(Surface *);
extern "C" void startup__writeWordTripleAt0x18_0x8_0x10(Surface *, s32);
extern "C" void startup__writeWordTripleAt0x1C_0xC_0x14(Surface *, s32);
extern "C" void func_00105528(Surface *);
extern "C" void func_001056A0(Surface *);
extern "C" void func_00105728(Surface *);
extern "C" void func_00453A58(float angle, float size, float uvExtent, float yOffset);
extern "C" void pgluCacheTexSetPath3(Image *);
extern "C" void func_0049CC48(Tex0 *);
extern "C" void func_004A1638(s32);
extern "C" void pglDepthMask(s32);
extern "C" void func_004A4550(s32, s32);
extern "C" void func_004A4910();
extern "C" void pglPushAttrib(s32);
extern "C" void func_004A5688();
extern "C" void func_004A5FE0(s32);
extern "C" void func_004A6668(float, float, float, float, float, float, float, float);
extern "C" void func_004AA1D8(float, float, float, float);
extern "C" void func_004AB040(s32);

extern "C" void func_00453BB0(Surface *surf, Image *img, s32 levels, float scale) {
    pglPushAttrib(0x887);
    float angle = scale * 0.5f;
    s32 width = 1 << img->tex0->tw;
    s32 size = 0x40;
    float fwidth = width;
    if (width < size) size = width;
    func_001055C0(surf);
    startup__writeWordTripleAt0x18_0x8_0x10(surf, size);
    s32 height = size * 3;
    float fsize = size;
    startup__writeWordTripleAt0x1C_0xC_0x14(surf, height);
    *(s32 *)((char *)surf + 4) = 0;
    func_00105528(surf);
    func_001056A0(surf);
    pgluCacheTexSetPath3(img);
    func_0049CC48(img->tex0);
    func_004AB040(6);
    func_004AB040(5);
    func_004AB040(4);
    func_004AB040(3);
    pglDepthMask(0);
    func_004AA1D8(1.0f, 1.0f, 1.0f, 1.0f);
    func_004A4550(3, 1);
    func_004A4550(2, 1);
    func_00453A58(0.0f, fsize, fwidth, -0.4f);
    func_004A5FE0(3);
    func_00453A58(angle, fsize, fwidth, 0.5f);
    func_004A5FE0(0);
    func_00105728(surf);
    func_004A6668(0.0f, 0.0f, fsize, fsize, 0.0f, fsize, fsize, height);
    func_004A4910();
    for (s32 i = 2; i < levels; i *= 2) {
        func_00453A58(0.0f, size, size, -0.4f);
        func_004A5FE0(3);
        angle *= 0.5f;
        func_00453A58(angle, size, size, 0.5f);
        func_004A5FE0(0);
        func_004A6668(0.0f, 0.0f, size, size, 0.0f, size, size, size * 3);
        func_004A4910();
    }
    func_004A5688();
    pglDepthMask(1);
    func_004A1638(5);
    startup__writeWordTripleAt0x1C_0xC_0x14(surf, size);
}
