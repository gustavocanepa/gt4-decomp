/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

/* ResultLicense: renders the trophy three times into an off-screen buffer,
 * each pass blended over the previous ones, on top of the frame. */

struct GSBuffer {
    s32 m0;
    s32 format;
    s32 m8;
    s32 mC;
    s32 x;         /* 0x10 */
    s32 y;
    s32 width;     /* 0x18 */
    s32 heightRaw;
    char pad20[8];
    s32 texture;   /* 0x28 */
    char pad2C[0x10];
    GSBuffer(s32 format, s32 width, s32 height) __asm__("func_001052E0");
    ~GSBuffer() __asm__("func_00105280");
    void setMode(s32 mode) __asm__("func_001054A0");
    void clear() __asm__("func_00105670");
    void bind() __asm__("func_001056A0");
    void load() __asm__("func_00105708");
    void bindTexture() __asm__("func_00105728");
    s32 height() __asm__("func_00105918");
};

struct Display {
    char pad0[0x1C];
    s32 interlace;      /* 0x1C */
    s32 wide;           /* 0x20 */
    char pad24[0x110];
    GSBuffer frame;     /* 0x134 */
};
extern Display D_006184D0;

extern "C" {
void func_0049AC00(float, float, float, float);
void func_004A1638(s32);
void func_004A26F0(s32);
void pglColorMask1ui(s32);
void pglDepthMask(s32);
void func_004A2A10(s32);
void pglPixelCenter(float, float);
void func_004A2C58(s32, s32, float);
void pglClearDepth(float);
void func_004A3998(s32, float);
void func_004A4550(s32, s32);
void RaceEntryCar__update(s32);
void func_004A53F8(void);
void func_004A5400(void);
void func_004A6788(float, float, float, float, float, float, float, float);
void func_004A6E20(float);
void func_004A7454(void);
void func_004A7844(float, float, float);
void func_004A7988(float);
void func_004A79B0(float);
void func_004A79D8(float);
void func_004AA168(s32);
void func_004AA1D8(float, float, float, float);
void func_004AB040(s32);
}

struct Param {
    float value;
    float pad[3];
    float get() const { return value; }
};

struct ResultLicense {
    char pad0[0x580];
    float spin;          /* 0x580 */
    Param eyeX;          /* 0x584 */
    Param eyeY;          /* 0x594 */
    Param eyeZ;          /* 0x5A4 */
    Param rotY;          /* 0x5B4 */
    Param rotX;          /* 0x5C4 */
    Param rotZ;          /* 0x5D4 */
    char pad5E4[0x30];
    float fade;          /* 0x614 */
    void setupLights() __asm__("func_003E1780");
    void drawTrophy() __asm__("func_003E1880");
    void rotateTrophy(float angle) __asm__("func_003E1A80");
    void renderTrophy(GSBuffer *target) __asm__("func_003E0FF8");
};

static inline float fixAspect(float aspect, s32 wide) {
    if (wide) return aspect * 0x1.555554p+0f;
    return aspect;
}

void ResultLicense::renderTrophy(GSBuffer *target) {
    GSBuffer depth(0, 640, 224);
    depth.clear();
    GSBuffer work(0, 640, 224);
    work.setMode(D_006184D0.interlace ? 9 : 0);
    work.bind();
    D_006184D0.frame.load();
    pglDepthMask(1);
    pglColorMask1ui(-1);
    pglClearDepth(1.0f);
    func_004AB040(4);
    RaceEntryCar__update(1);
    func_004A53F8();
    func_004A7454();
    func_0049AC00(50.0f, fixAspect(640.0f / 448.0f, D_006184D0.wide), 0.1f, 100.0f);
    RaceEntryCar__update(0);
    setupLights();
    s32 passes = 3;
    for (s32 i = 0; i < passes; i++) {
        func_004A53F8();
        if (i > 0) {
            rotateTrophy(spin / (float)(passes - 1));
        }
        func_004A7454();
        func_004A7844(eyeX.get(), eyeY.get(), eyeZ.get());
        func_004A79B0(rotX.get());
        func_004A7988(rotY.get());
        func_004A79D8(rotZ.get());
        work.bind();
        target->bindTexture();
        func_004AB040(6);
        func_004A1638(5);
        func_004A26F0(1);
        func_004A6E20(100.0f);
        func_004A4550(3, 0);
        func_004A4550(2, 0);
        func_004AA1D8(1.0f, 1.0f, 1.0f, 1.0f);
        func_004A2A10(0);
        pglPixelCenter(0.5f, 0.5f);
        float w = (float)work.width;
        float h = (float)work.height();
        func_004A6788(0.0f, 0.0f, w, h, (float)target->x, (float)target->y,
                      (float)(target->x + target->width), (float)(target->y + target->heightRaw));
        func_004A26F0(3);
        func_004A2A10(work.texture);
        func_004A2C58(3, i, 1.0f);
        drawTrophy();
        func_004A3998(6, 1.0f / (float)(i + 1));
        func_004A5400();
    }
    RaceEntryCar__update(1);
    func_004A5400();
    RaceEntryCar__update(0);
    func_004AB040(5);
    func_004A1638(6);
    pglColorMask1ui(0xFFFFFF);
    pglDepthMask(0);
    func_004A4550(2, 1);
    func_004A4550(3, 1);
    func_004AA168(0x80FFFFFF);
    target->bind();
    func_004A2A10(0);
    func_004A3998(5, fade);
}
