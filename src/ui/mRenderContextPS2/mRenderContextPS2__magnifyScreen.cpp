/* Framebuffer records have a 0x3C-byte stride; the active index is at 0x78. */
struct Entry { int w[15]; };
struct Table { Entry e[2]; int m78; };
extern Table D_0061850C;
extern "C" void func_00105728(void *);
extern "C" int func_00105818(Entry *);
extern "C" void func_004A1638(unsigned int);
extern "C" void func_004AB040(unsigned int);
extern "C" void func_004A2808(signed char, float);
extern "C" void func_004AA168(unsigned int);
extern "C" int func_004A2A10(int);
extern "C" void func_004A6668(float,float,float,float,float,float,float,float);
/* magnifyScreen: render the active buffer using inset texture coordinates. */
extern "C" void mRenderContextPS2__magnifyScreen(void *self, float x, float y, float scale, float border, unsigned int color)
{
    Table *t = &D_0061850C;
    Entry *e = &t->e[t->m78];
    func_00105728(e);
    func_004A1638(6);
    func_004AB040(4);
    func_004AB040(5);
    func_004AB040(100);
    func_004AB040(8);
    func_004AB040(9);
    func_004A2808(100, scale);
    func_004AA168(color);
    func_004A2A10(0);
    int height = func_00105818(e);
    int width = e->w[2];
    float bottom = (float)height - (border + border);
    float right = (float)width - (border + border);
    func_004A6668(0.0f, 0.0f, (float)width, (float)func_00105818(e),
                  border, border, right, bottom);
    func_004A2A10(t->e[t->m78].w[10]);
    func_004A2808(0x44, 1.0f);
}
