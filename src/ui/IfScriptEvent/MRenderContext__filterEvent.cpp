extern "C" {
void mRenderContext__initHandleFromCast(void *) throw();
void mRenderContextHandle__destroy(void *, int) throw();
void hFunctionObject__initHandleFromCast(void *, void *);
void hFunctionObjectHandle__copyRetained(void *, void *);
void hFunctionObjectHandle__destroy(void *, int);
void ui__forwardWordAt0x10_00231960(void *, void *);
}
extern char IfScriptEvent__vtable[];
extern char MEventFilter__vtable[];
struct Filter { char *vtable; int member[3]; };
extern "C" void MRenderContext__filterEvent(void *arg0, void *arg1, int arg2, void *arg3) {
    void *buf0[4];
    struct Filter buf1;
    int buf2[4];
    if (arg2 == 1) {
        mRenderContext__initHandleFromCast(buf0);
        int *p2 = buf2;
        struct Filter *p1 = &buf1;
        hFunctionObject__initHandleFromCast(p2, arg3);
        p1->vtable = MEventFilter__vtable;
        p1->vtable = IfScriptEvent__vtable;
        hFunctionObjectHandle__copyRetained(p1->member, p2);
        hFunctionObjectHandle__destroy(p2, 2);
        ui__forwardWordAt0x10_00231960(buf0[0], p1);
        p1->vtable = IfScriptEvent__vtable;
        hFunctionObjectHandle__destroy(p1->member, 2);
        p1->vtable = MEventFilter__vtable;
        mRenderContextHandle__destroy(buf0, 2);
    }
}
