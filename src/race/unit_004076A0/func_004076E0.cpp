/* compiler: ee-gcc2.96-nsa-nogcse */
#include "types.h"

// Partial layouts. Front and rear are inferred from the paired tire selectors.
struct Entry {
    s64 id;
    char unknown[0x58];
    s64 frontId, rearId;
};
extern "C" int func_004462E0(Entry *);
extern "C" int func_00446320(Entry *);
extern "C" int func_00441300(int);
extern "C" s64 func_004454C0(Entry *);
extern "C" int func_00449E10(void *, s64);

enum { TireKinds = 13, WordCount = (TireKinds + 31) / 32 };

struct Choices {
    char unknown[0x3c];
    struct Membership {
        int count;
        u32 words[WordCount];  // +0x40 in Choices

        void clearBits() {
            for (int i = 0; i < WordCount; ++i)
                words[i] = 0;
        }
        void increment() { ++count; }
    } members;

    void insert(int index) {
        // As in 004078D0, compute the word offset relative to the choice set.
        u32 offset = 0x40 + (index >> 5) * sizeof(u32);
        u32 *word = (u32 *)((char *)this + offset);
        u32 mask = 1u << (index & 31);
        u32 old = *word;
        if (!(old & mask)) {
            *word = old | mask;
            members.increment();
        }
    }
};

struct Selection {
    int position, unknown;
    Choices choices;
    void reset() {
        position = 0;
        choices.members.count = 0;
        choices.members.clearBits();
    }
};
struct State {
    Selection front, rear;
    s64 frontId, rearId;
    int initialized, unknown;
    char resource[1];  // Start of the embedded resource, released by 004078A0.
};

extern "C" void func_004076E0(State *state, Entry *entry) {
    state->front.reset();
    state->rear.reset();

    // Start with every tire in the installed tire's group. 004078D0 can filter these sets.
    int front = func_004462E0(entry);
    int rear = func_00446320(entry);
    int frontGroup = func_00441300(front);
    int i;
    for (i = 0; i < TireKinds; ++i)
        if (func_00441300(i) == frontGroup)
            state->front.choices.insert(i);
    int rearGroup = func_00441300(rear);
    for (i = 0; i < TireKinds; ++i)
        if (func_00441300(i) == rearGroup)
            state->rear.choices.insert(i);

    // Rebuilding the choices leaves the original IDs and loaded resource intact.
    if (!state->initialized) {
        func_00449E10(state->resource, func_004454C0(entry));
        state->initialized = 1;
        state->frontId = entry->frontId;
        state->rearId = entry->rearId;
    }
}
