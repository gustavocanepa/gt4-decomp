struct Ctx { int handle; int pad[3]; };
struct Str { int p; int pad[3]; int get() const { return p; } };
extern "C" void mComposite__initHandleFromCast(Ctx *c);
extern "C" void mCompositeHandle__destroy(Ctx *c, int flags);
extern "C" void mWidget__initHandleFromCast(Str *s, const char *text);
extern "C" void mWidgetHandle__destroy(Str *s, int flags);
extern "C" void func_00206EC0(int handle, int str);

extern "C" void MComposite__movetoLast(void *self, void *unused, int argc, const char *arg)
{
    if (argc > 0) {
        Ctx c;
        mComposite__initHandleFromCast(&c);
        Str s;
        mWidget__initHandleFromCast(&s, arg);
        func_00206EC0(c.handle, s.get());
        mWidgetHandle__destroy(&s, 2);
        mCompositeHandle__destroy(&c, 2);
    }
}
