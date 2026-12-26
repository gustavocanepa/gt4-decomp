#ifndef GT4_LIBSTREAM_THREAD_H
#define GT4_LIBSTREAM_THREAD_H

/* The stream library's thread object and the calls that create and start one.
 * Layouts and pointer roles come from the matched constructors, wrappers and
 * callers; class and field names are inferred. */

/* Entry point and its argument. 005786F0, the common thread entry, calls
 * entry(arg). Copied into the thread as one eight-byte value. */
struct ThreadCallback {
    void (*entry)(void *);
    void *arg;
    ThreadCallback() : entry(0), arg(0) {}
    ThreadCallback(void (*fn)(void *), void *argument) : entry(fn), arg(argument) {}
};

/* External EE ABI descriptor words. Creation consumes these records synchronously; the
 * running thread keeps typed callback pointers. The ABI stores 32-bit pointer representations. */
typedef unsigned int ThreadAddress;
struct ThreadDescriptor {
    ThreadAddress entryAddress, argumentAddress;
    ThreadDescriptor() : entryAddress(0), argumentAddress(0) {}
    ThreadDescriptor(void (*fn)(void *), void *arg)
       : entryAddress(reinterpret_cast<ThreadAddress>(fn)), argumentAddress(reinterpret_cast<ThreadAddress>(arg)) {}
};
/* POD stack request also appears in unions/static records; StackDescriptor constructs it
 * from a host pointer for callers that build temporary requests. */
struct StackWords {
    ThreadAddress baseAddress; unsigned byteSize;
};
struct StackDescriptor {
    StackWords words;
    StackDescriptor(void *p, unsigned n) { words.baseAddress = reinterpret_cast<ThreadAddress>(p); words.byteSize = n; }
    const StackWords &encoded() const { return words; }
};

/* A block of memory. As a stack for a new thread, a null start asks for an
 * allocated block and a zero size asks for the default size. */
#include "libstream/memory_range.h"

/* The completion event (00574D78, waited for by 00578908) and the thread id:
 * the EE id in the low byte, a 16-bit generation count above it, or -1. */
struct ThreadBase {
    ThreadEvent event;
    int id;
    int unknown34;
    ThreadBase() __asm__("func_005787A0");
};

/* The object occupies the last 0x50 bytes of the thread's own stack block. */
struct Thread : ThreadBase {
    ThreadCallback callback;
    int detached;      /* nonzero: destroyed when the entry returns; zero: signals event */
    int ownsStack;     /* nonzero: stack.start was allocated and is freed with the thread */
    MemoryRange stack; /* start of the block; size excludes this object */
    Thread(int detachedState) __asm__("func_00574FC8");
};

typedef char ThreadSizeCheck[sizeof(Thread) == 0x50 ? 1 : -1];
typedef char ThreadDescriptorSizeCheck[sizeof(ThreadDescriptor) == sizeof(ThreadCallback) && sizeof(ThreadDescriptor) == 8 ? 1 : -1];
typedef char StackWordsSizeCheck[sizeof(StackWords) == 8 ? 1 : -1];

extern "C" {
/* Create a thread, not yet started. The shorter forms pass an empty stack
 * range, an empty callback, or both. */
Thread *func_00578968(const ThreadDescriptor &callback, const StackWords &stack, int priority);
Thread *func_00575098(const ThreadDescriptor &callback, int priority);
Thread *func_005750C0(const StackWords &stack, int priority);
Thread *func_00575070(int priority);

/* Start a created thread. */
void func_005788B8(Thread *thread);

/* EE priority of a priority class, the library priority of an EE priority
 * (minus 0x40), and back again, clamped to 2..0x7E. */
int func_00578B50(unsigned int priorityClass, int offset);
int func_00578610(int eePriority);
int func_005785F0(int priority);

/* Aligned allocation, retried until it succeeds. */
void *func_00578CF0(int align, unsigned size);

/* The part of range that starts and ends on whole multiples of align. */
MemoryRange func_00579CB8(const MemoryRange &range, unsigned align);
}

#endif
