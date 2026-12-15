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
    struct Counter {
        int value;

        void increment() { ++value; }
    } count;
    u32 words[WordCount];

    void insert(int index) {
        u32 old = words[index >> 5];
        u32 mask = 1u << (index & 31);
        if (!(old & mask)) {
            words[index >> 5] = old | mask;
            count.increment();
        }
    }
};

struct Selection {
    int position, unknown;
    Choices choices;

    void reset() {
        position = 0;
        choices.count.value = 0;
        for (int i = 0; i < WordCount; ++i)
            choices.words[i] = 0;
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
