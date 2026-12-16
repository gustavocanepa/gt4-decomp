/* compiler: ee-gcc2.96-no-strict-aliasing */
struct View {
    char unknown[0x18];
    int width, height;
    char rest[0x1c];
};
struct Rect {
    int x, y, w, h;
};
// Provisional layout from func_00399F00, which fills all five levels.
struct Pyramid {
    char settings[0x2c];
    View texture;
    int lastLevel;
    Rect levels[5];
};

extern "C" {
void func_00105728(View *);
int func_00105918(View *);
void func_004A4550(unsigned, int);
void func_004A4810(int, unsigned, unsigned);
void func_004AB040(unsigned);
void func_004A1638(unsigned);
void func_004AA1D8(float, float, float, float);
void func_004A6788(float, float, float, float, float, float, float, float);
}

extern "C" void func_0039A2F0(Pyramid *p, View *target, int level,
                              float alpha, float red, float green, float blue) {
    // Callers supply a nonnegative level. lastLevel is an inclusive index.
    if (level > p->lastLevel)
        return;

    func_00105728(&p->texture);
    int x = p->levels[level].x;
    int y = p->levels[level].y;
    int w = p->levels[level].w;
    int h = p->levels[level].h;

    // Clamp sampling to this level. The clamp bounds are inclusive.
    func_004A4550(4, 2);
    func_004A4550(5, 2);
    func_004A4810(0, x, x + w - 1);
    func_004A4810(1, y, y + h - 1);
    if (alpha == 1.0f)
        func_004AB040(6);
    else
        func_004A1638(6);

    float origin = 0.0f;
    func_004AA1D8(red, green, blue, alpha);
    float width = (float)target->width;
    func_004A6788(origin, origin, width, (float)func_00105918(target),
                  (float)x, (float)y, (float)(x + w), (float)(y + h));
}
