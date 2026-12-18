/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int u32;
struct G { char pad[0x38CC4]; int flag; };
extern "C" G *D_00622F4C;
struct Image {
    int f0;
    char *data;
    int f8, fC;
    int width, height;
    int cols, rows;
    int channels;
    float aspect;
};
extern "C" {
int func_004997B0(int, u32, u32, void *);
void pgluTriangleStrip3fv(int, float *, float *, int, int, int);
void func_004A1638(int);
void pglBlendFunc(int, float);
void pglDepthMask(int);
void func_004A2C58(int, int, float);
void func_004A4550(int, int);
void pgluTexRegion_SetClampSettings(int, u32, u32);
float *func_004A5B70(int);
void func_004A7844(float, float, float);
void func_004A7890(float, float, float);
void func_004A79D8(float);
void func_004AA1D8(float, float, float, float);
void func_004AB040(int);
}
static inline u32 pow2(u32 n) {
    int r;
    --n;
    __asm__("plzcw %0, %1" : "=r"(r) : "r"(n));
    return 1U << ((r & 31) ^ 31);
}
static inline float ratio(u32 n) {
    float v = (float)n;
    return v / (float)pow2(n);
}
static inline int tilebytes(Image *p) { return p->width * p->channels * p->height; }
static inline void swapf(float *a, float *b) {
    float t = *a;
    *a = *b;
    *b = t;
}

extern "C" void func_00331E80(Image *img, int rotate, float width, float height, int passes, float x, float y, float scale) {
    int flag = D_00622F4C->flag;
    if (flag) width /= 0.75f;
    float ar = width / height;
    float aspect = img->aspect;
    if (rotate) aspect = 1.0f / aspect;
    float w = width, h = height;
    if (ar < aspect) h = width / aspect;
    else w = aspect * height;
    float half = 0.5f;
    if (flag) func_004A7890(0.75f, 1.0f, 1.0f);
    func_004A7844(width * half, height * half, 0.0f);
    func_004A7890(scale, scale, scale);
    func_004A7844(x, y, 0.0f);
    if (rotate) {
        swapf(&w, &h);
        func_004A79D8(90.0f);
    }
    func_004A7844(-w * half, -h * half, 0.0f);
    u32 tw = img->width, th = img->height;
    func_004A4550(4, 2);
    func_004A4550(5, 2);
    pgluTexRegion_SetClampSettings(0, 0, tw - 1);
    pgluTexRegion_SetClampSettings(1, 0, th - 1);
    func_004A4550(3, 1);
    func_004A4550(2, 1);
    func_004AA1D8(1.0f, 1.0f, 1.0f, 1.0f);
    func_004AB040(5);
    func_004AB040(4);
    func_004A1638(6);
    pglDepthMask(0);
    float u = ratio(tw), v = ratio(th);
    int cols = img->cols, rows = img->rows;
    float dx = w / (float)cols, dy = h / (float)rows;
    for (int j = 0; j < rows; ++j) {
        for (int i = 0; i < cols; ++i) {
            func_004997B0(1, tw, th, img->data + tilebytes(img) * (j * img->cols + i));
            float left = dx * (float)i, top = dy * (float)j;
            float bottom = top + dy;
            func_004A1638(2);
            float *p = func_004A5B70(3), *q = func_004A5B70(2);
            float right = left + dx;
            p[0] = left; p[1] = top; p[2] = 0;
            p[3] = right; p[4] = top; p[5] = 0;
            p[6] = left; p[7] = bottom; p[8] = 0;
            p[9] = right; p[10] = bottom; p[11] = 0;
            q[0] = 0; q[1] = 0; q[2] = u; q[3] = 0;
            q[4] = 0; q[5] = v; q[6] = u; q[7] = v;
            for (int k = 0; k < passes; ++k) {
                pglBlendFunc(100, 1.0f / ((float)k + 1.0f));
                func_004A2C58(passes, k, 0.7f);
                pgluTriangleStrip3fv(4, p, q, 0, 0, 0);
            }
        }
    }
}
