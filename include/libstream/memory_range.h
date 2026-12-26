#ifndef GT4_LIBSTREAM_MEMORY_RANGE_H
#define GT4_LIBSTREAM_MEMORY_RANGE_H
typedef struct MemoryRange {
    char *start;
    unsigned size;
#ifdef __cplusplus
    MemoryRange() : start(0), size(0) {}
    MemoryRange(void *address, unsigned bytes) : start((char *)address), size(bytes) {}
    MemoryRange(const MemoryRange &other) : start(other.start), size(other.size) {}
#endif
} MemoryRange;

/* The completion event is initialized by the existing 00574D78 constructor. */
typedef struct ThreadEvent {
    char storage[0x28];
    int state28, state2C;
#ifdef __cplusplus
    ThreadEvent() __asm__("func_00574D78");
#endif
} ThreadEvent;

/* The fields observed in 00575228 and its initializer (00575188). */
typedef struct StreamBufferState {
    ThreadEvent event;
    int m30;
    MemoryRange m34;
    unsigned m3C;
    int m40;
    char *m44;
    int m48;
    char *m4C;
    int m50, m54;
#ifdef __cplusplus
    StreamBufferState(const MemoryRange &buffer) __asm__("func_00575188");
#endif
} StreamBufferState;
#ifdef __cplusplus
extern "C" {
#endif
void func_00575228(StreamBufferState *self, const MemoryRange *buffer);
#ifdef __cplusplus
}
#endif
#endif
