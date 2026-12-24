/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Context {
    void *result;
    int key;
    int depth;
};

struct Index {
    void *root;
    int pad4;
    unsigned long hash;
};

struct VoiceListEntry;
extern "C" VoiceListEntry *func_0055C758(void *root, unsigned long hash);
extern "C" void func_0055C9A0(void *, void *, void (*)(void *, int), int, void (*)(int));
extern "C" void func_0055D070(void *, int);
extern "C" void func_0055D028(int);

extern "C" void *func_0055D0B0(void *obj, int key)
{
    Index *self = (Index *)obj;
    void *r = func_0055C758(self->root, self->hash);
    if (r != 0)
        return r;
    Context ctx;
    ctx.key = key;
    ctx.result = 0;
    ctx.depth = 0;
    func_0055C9A0(self->root, self, func_0055D070, (int)&ctx, func_0055D028);
    return ctx.result;
}
