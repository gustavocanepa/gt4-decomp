/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Creates a thread object for a callback. The thread's stack is the given buffer, or a newly allocated block when the
 * buffer has no address (0x2000 bytes when it has no size). The block is aligned to 16 bytes and the thread object
 * itself is placed at the top of it. The EE thread is created, retrying until the kernel accepts it. Returns the
 * object; its id is the kernel thread id tagged with a 16-bit generation count, which func_00578618 checks. */
#include "libstream/thread.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *where) throw() { return where; }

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
extern int D_00874950[];
extern char D_006DDDF0[];
extern "C" void func_005786F0(void *thread);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void *memset(void *, int, unsigned int);
extern "C" int func_005ADAA0(ThreadParameters *param);
extern "C" void func_00577F80(void);

extern "C" Thread *func_00578968(const ThreadDescriptor &callback, const StackWords &buffer, int priority) {
    unsigned size = buffer.byteSize;
    char *mem = reinterpret_cast<char *>(buffer.baseAddress);
    int owned = 0;
    if (size == 0)
        size = 0x2000;
    if (mem == 0) {
        mem = (char *)func_00578CF0(0x10, size);
        owned = 1;
    }
    MemoryRange block(mem, size);
    MemoryRange aligned = func_00579CB8(block, 0x10);
    unsigned objectSize = sizeof(Thread);
    unsigned stackSize = aligned.size > objectSize ? aligned.size - objectSize : 0;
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
    // Copy the two EE address words into the typed callback object (both size 8).
    // This is the creation ABI, not a claim that addresses are 32-bit on a native PC.
    memcpy(&t->callback, &callback, sizeof(callback));
    t->ownsStack = owned;
    t->stack = MemoryRange(mem, stackSize);
    return t;
}
