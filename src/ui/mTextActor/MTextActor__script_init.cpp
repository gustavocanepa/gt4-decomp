struct Ctx { int handle; int pad[3]; };
struct Str { int p; int pad[3]; int get() const { return p; } };
extern "C" void mTextActor__initHandleFromCast(Ctx *c);
extern "C" void mTextActorHandle__destroy(Ctx *c, int flags);
extern "C" void mTextFace__initHandleFromCast(Str *s, const char *text);
extern "C" void mTextFaceHandle__destroy(Str *s, int flags);
extern "C" void func_002E4358(int handle, int str);

extern "C" void MTextActor__script_init(void *self, void *unused, int argc, const char *arg)
{
    if (argc > 0) {
        Ctx c;
        mTextActor__initHandleFromCast(&c);
        Str s;
        mTextFace__initHandleFromCast(&s, arg);
        func_002E4358(c.handle, s.get());
        mTextFaceHandle__destroy(&s, 2);
        mTextActorHandle__destroy(&c, 2);
    }
}
