/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Photo lab loop: sets the global project state's menu argument to an empty string, allocates a 0x14004-byte
 * photo buffer, then repeatedly runs a MenuGameObject project ("print" after a print request, otherwise
 * "labomode") with the shared menu data pointing at the buffer and a local work area. After each run the
 * name left in the project state decides: "develop" develops the buffer (func_001C7BF8) and runs the menu again,
 * "print" requests the print project, "exit" ends the loop. Frees the buffer and returns the result of
 * the last project. */
typedef int s32;

extern "C" void func_0042FC98(void *, const char *);
extern "C" s32 func_0057F238(const char *, const char *);
extern "C" void *exception__structor_0(s32);
extern "C" void func_005C1628(void *) throw();
extern "C" void func_00109A78(void *);
extern "C" void func_00109AB8(void *, s32);
extern "C" s32 GranTurismo4__MenuGameObject__startProject(void *, const char *, void *);
extern "C" void func_001D3AD0(void *);
extern "C" void func_001C7BF8(char *);

struct Project {
    char pad0[0xB4];
    char result[0x20];
    void setMenuArg(const char *name) { func_0042FC98(this, name); }
    const char *getResult() const { return result; }
};
struct Game {
    char pad0[0x3A368];
    Project project;
};
struct Work {
    char data[0xC80];
    s32 count;
};
struct Shared {
    char pad0[0x1C];
    char *buffer;
    Work *work;
};
extern Game *D_00622F4C;
extern "C" Shared *func_001D3A60(void);

struct Buffer {
    char *p;
    Buffer() { p = (char *)exception__structor_0(0x14004); }
    ~Buffer() { func_005C1628(p); }
    char *get() { return p; }
};
struct Menu {
    char pad[0xB0];
    Menu() { func_00109A78(this); }
    ~Menu() { func_00109AB8(this, 2); }
    s32 startProject(const char *name, void *arg) { return GranTurismo4__MenuGameObject__startProject(this, name, arg); }
};


extern "C" s32 func_001C7A88(void) {
    Project &project = D_00622F4C->project;
    project.setMenuArg("");
    Work work;
    work.count = 0;
    Buffer buf;
    s32 result;
    bool print = false;
    for (;;) {
        {
            Menu menu;
            func_001D3AD0(func_001D3A60());
            func_001D3A60()->buffer = buf.get();
            func_001D3A60()->work = &work;
            result = menu.startProject(print ? "print" : "labomode", 0);
        }
        const char *next = project.getResult();
        print = false;
        if (func_0057F238(next, "develop") == 0) {
            func_001C7BF8(buf.get());
            continue;
        }
        print = func_0057F238(next, "print") == 0;
        if (func_0057F238(next, "exit") == 0) break;
    }
    return result;
}
