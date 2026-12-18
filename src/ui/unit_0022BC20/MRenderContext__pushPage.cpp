/* MRenderContext__startPage without the list opening call: builds a context handle from arg1, adds the object of
   each of the count names through a temporary handle and closes the list. Same guarded loop shape. */
extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" void mRenderContextHandle__destroy(void *, int);
extern "C" void func_0022F890(void *, void *);
extern "C" void func_0022F948(void *);
extern "C" void mRootWindow__initHandleFromCast(void *, void *);
extern "C" void mRootWindowHandle__destroy(void *, int);

struct Handle {
    void *p;
    int pad[3];
};

static inline void *get(Handle *h) { return h->p; }

extern "C" void MRenderContext__pushPage(void *arg0, void *arg1, int count, void **names)
{
    if (count > 0) {
        Handle ctx;
        int i;
        mRenderContext__initHandleFromCast(&ctx, arg1);
        Handle obj;
        Handle *pobj;
        i = 0;
        if (i < count) {
            pobj = &obj;
            for (; i < count; i++) {
                void *list = ctx.p;
                mRootWindow__initHandleFromCast(&obj, &names[i]);
                func_0022F890(list, get(&obj));
                mRootWindowHandle__destroy(pobj, 2);
            }
        }
        func_0022F948(ctx.p);
        mRenderContextHandle__destroy(&ctx, 2);
    }
}
