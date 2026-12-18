/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef short s16;
typedef int s32;

struct VEntry { s16 delta; s16 index; void (*fn)(void *); };
struct Rect { char pad0[8]; int width; int padC; int x, y, dx, dy; };

struct mRenderContextPS2Layout {
    int first;
    VEntry *vtbl;
    char pad[0x1D5C - 8];
    Rect rect;
    char pad2[0x1C];
    int enabled;
};

extern "C" int ui__readWordAt0x10_00215B80(void *) throw();
extern "C" Rect *func_00214F80(int) throw();
extern "C" int func_00105818(Rect *);
extern "C" void func_004A6788(float, float, float, float, float, float, float, float);

extern "C" void mRenderContextPS2__virtual_71(mRenderContextPS2Layout *self) {
    if (self->enabled != 0) {
        VEntry *e = &self->vtbl[71];
        e->fn((char *)self + e->delta);
        Rect *r = func_00214F80(ui__readWordAt0x10_00215B80(self));
        float width = (float)r->width;
        float height = (float)func_00105818(r);
        Rect *rect = &self->rect;
        func_004A6788(0.0f, 0.0f, width, height, (float)rect->x, (float)rect->y, (float)(rect->x + rect->dx), (float)(rect->y + rect->dy));
    }
}
