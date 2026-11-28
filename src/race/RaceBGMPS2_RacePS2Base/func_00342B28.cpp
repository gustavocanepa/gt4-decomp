/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

/* RacePS2Base: blends the previous frame's three colour planes over the
 * screen (motion blur) while the blur rate is positive. */

struct RenderTarget {
    char pad0[0x18];
    s32 width;
    char pad1C[0xC];
    s32 mode;      /* 0x28 */
    void setMode(s32 m) __asm__("func_001054A0");
    void bind() __asm__("func_001056A0");
    s32 height() __asm__("func_00105918");
};

struct View {
    s32 m0;
    s32 state;
    char pad8[0x34];
};
struct ViewPair {
    View v[2];
    s32 cur;
    View *other() { return &v[1 - cur]; }
};
extern ViewPair D_0061850C;
extern u8 *D_00618640;

extern "C" {
s32 func_004AB030(void);
void func_004A9228(s32);
void func_004A4910(void);
void func_004AA168(s32);
void func_004A4B40(s32, s32);
void func_004A4C58(s32);
void func_004A4930(s32);
void func_004AB040(s32);
void func_004A1638(s32);
void func_004A2808(s32, float);
void func_004A29A8(s32);
void func_004A4418(s32, s32);
void func_004A4550(s32, s32);
void func_004A4810(s32, s32, s32);
s32 func_004A7C60(void);
void func_004A2B58(float, float, float, float);
void func_004A2B10(float, float);
void func_004A4100(s32, u8 *, s32, s32);
void func_004A2980(s32);
void func_004A6788(float, float, float, float, float, float, float, float);
}

struct RacePS2Base {
    char pad0[0xCF3C];
    float blurRate;       /* 0xCF3C */
    char padCF40[0x18];
    u8 blurEnabled;       /* 0xCF58 */
    s8 blurCamera;        /* 0xCF59 */
    void renderBlur(RenderTarget *target) __asm__("func_00342B28");
};

void RacePS2Base::renderBlur(RenderTarget *target) {
    if (blurEnabled && blurCamera >= 0 && D_0061850C.other()->state == 1 && 0.0f < blurRate) {
        s32 mode = target->mode;
        target->setMode(0);
        float v = 0.5f;
        float u = 0.5f;
        float screenW = 640.0f;
        float screenH = 224.0f;
        target->bind();
        s32 ctx = func_004AB030();
        func_004A9228(ctx);
        func_004A4910();
        func_004AA168(0x80FFFFFF);
        func_004A4B40(ctx, 0);
        func_004A4C58(0);
        func_004A4930(4);
        func_004AB040(5);
        func_004AB040(4);
        func_004AB040(3);
        func_004AB040(8);
        func_004A1638(6);
        func_004A2808(100, blurRate * blurRate);
        func_004A29A8(0);
        func_004A4418(640, 224);
        func_004A4550(4, 2);
        func_004A4550(5, 2);
        func_004A4810(0, 0, 639);
        func_004A4810(1, 0, 223);
        func_004A4550(2, 1);
        func_004A4550(3, 1);
        float w = (float)target->width;
        float h = (float)target->height();
        s32 camera = func_004A7C60();
        if (camera != blurCamera) {
            v = 1.0f;
            if (camera != 4) {
                v = 0.0f;
            }
        }
        func_004A2B58(0.0f, 0.0f, 1.0f, 1.0f);
        func_004A2B10(u, v);
        u8 *red = D_00618640;
        u8 *green = red + 0x23000;
        u8 *blue = red + 0x46000;
        func_004A4100(0, red, 0x1B, 640);
        func_004A2980(0x0000FF);
        func_004A6788(0.0f, 0.0f, w, h, 0.0f, 0.0f, screenW, screenH);
        func_004A4100(0, green, 0x1B, 640);
        func_004A2980(0x00FF00);
        func_004A6788(0.0f, 0.0f, w, h, 0.0f, 0.0f, screenW, screenH);
        func_004A4100(0, blue, 0x1B, 640);
        func_004A2980(0xFF0000);
        func_004A6788(0.0f, 0.0f, w, h, 0.0f, 0.0f, screenW, screenH);
        func_004A2980(-1);
        func_004A29A8(1);
        func_004A4550(2, 1);
        func_004A4550(3, 1);
        target->setMode(mode);
    }
}
