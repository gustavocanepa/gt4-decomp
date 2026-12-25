/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Creates a thread object for a callback. The thread's stack is the given buffer, or a newly allocated block when the
 * buffer has no address (0x2000 bytes when it has no size). The block is aligned to 16 bytes and the thread object
 * itself is placed at the top of it. The EE thread is created, retrying until the kernel accepts it. Returns the
 * object; its id is the kernel thread id tagged with a 16-bit generation count, which func_00578618 checks. */
typedef unsigned int size_t;
inline void *operator new(size_t, void *where) throw() { return where; }

struct Callback {
    void (*fn)(void *);
    void *arg;
};

struct Range {
    char *start;
    unsigned size;
    Range() : start(0), size(0) {}
    Range(char *s, unsigned n) : start(s), size(n) {}
};

struct ThreadParameters {
    int status;
    void (*entry)(void *);
    void *stack;
    int stack_size;
    void *global_pointer;
    int priority, initial_priority;
    unsigned int attributes;
    const char *option;
    int wait_type, wait_id, wakeup_count;
};

/* The base class; its constructor is func_005787A0. */
struct func_005787A0 {
    char pad[0x30];
    int id;
    int pad34;
    func_005787A0();
};

/* The thread class keeps its address name, as in func_00574FC8.cpp, where its constructor is defined. */
struct func_00574FC8 : func_005787A0 {
    Callback callback;
    int state;
    int ownsStack;
    Range stack;
    func_00574FC8(int state);
};
typedef func_00574FC8 Thread;

extern int D_00874950[];
extern char D_006DDDF0[];
extern "C" void func_005786F0(void *thread);
extern "C" char *func_00578CF0(int align, unsigned size);
extern "C" Range func_00579CB8(const Range &in, unsigned align);
extern "C" void *memset(void *, int, unsigned int);
extern "C" int func_005785F0(int priority);
extern "C" int func_005ADAA0(ThreadParameters *param);
extern "C" void func_00577F80(void);

/* a - b, or 0 when b is not smaller than a. */
static inline unsigned clampedSub(unsigned a, unsigned b) { return a > b ? a - b : 0; }

extern "C" Thread *func_00578968(const Callback &callback, const Range &buffer, int priority) {
    unsigned size = buffer.size;
    char *mem = buffer.start;
    int owned = 0;
    if (size == 0)
        size = 0x2000;
    if (mem == 0) {
        mem = func_00578CF0(0x10, size);
        owned = 1;
    }
    Range block(mem, size);
    Range aligned = func_00579CB8(block, 0x10);
    unsigned stackSize = clampedSub(aligned.size, sizeof(Thread));
    char *stack = aligned.start;
    ThreadParameters param;
    memset(&param, 0, sizeof(param));
    param.entry = func_005786F0;
    param.stack = stack;
    param.stack_size = stackSize;
    param.global_pointer = D_006DDDF0;
    param.priority = func_005785F0(priority);
    Thread *t = new (stack + stackSize) Thread(0);
    int id;
    while ((id = func_005ADAA0(&param)) == -1)
        func_00577F80();
    int gen = D_00874950[id];
    gen = (gen + 1) & 0xFFFF;
    D_00874950[id] = gen;
    t->id = id | (gen << 8);
    t->callback = callback;
    t->ownsStack = owned;
    t->stack = Range(mem, stackSize);
    return t;
}
