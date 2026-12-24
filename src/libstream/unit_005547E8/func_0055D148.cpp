struct Filter { void *root; };
struct Candidate { void *voice; int minimum; };
typedef void (*Visit)(void *, int);
typedef void (*Finish)(int);
extern "C" void func_0055D120(void *, int);
extern "C" void func_0055D028(int);
extern "C" void func_0055C9A0(void *, void *, Visit, int, Finish);

extern "C" void *func_0055D148(void *obj, int filtered)
{
    Filter *f = (Filter *)obj;
    Candidate c;
    c.voice = 0;
    c.minimum = 0x7FFFFFFF;
    if (filtered)
        func_0055C9A0(f->root, f, func_0055D120, (int)&c, func_0055D028);
    else
        func_0055C9A0(f->root, f, func_0055D120, (int)&c, 0);
    return c.voice;
}
