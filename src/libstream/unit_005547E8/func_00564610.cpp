/* Sets up the ring for `capacity` frames of `frameSize` bytes in work buffer 6 and clears them. */
#include "libstream/frame_ring.h"

extern char D_006C8D98[];

extern "C" void *func_005A48D8(void *, s32, s32);
extern "C" s32 func_005ADCA0(void *);
extern "C" char *func_00563408(s32);

extern "C" void *func_00564610(FrameRing *ring, s32 frameSize, s32 capacity, s32 arg3, s32 arg4) {
    s32 buf[4];
    s32 spare[4];
    s32 zero;
    s32 n;
    char *frames;

    zero = 0;
    n = 0x2C;
    func_005A48D8(ring, zero, n);
    ring->lockSema = func_005ADCA0(D_006C8D98);
    ring->totalSize = frameSize * capacity;
    frames = func_00563408(6);
    ring->frames = frames;
    func_005A48D8(frames, zero, ring->totalSize);
    ring->frameSize = frameSize;
    ring->unk24 = arg3;
    ring->unk28 = arg4;
    ring->capacity = capacity;
    ring->readIndex = 0;
    ring->writeIndex = 0;
    ring->ready = 0;
    buf[2] = capacity;
    buf[1] = capacity;
    ring->freeSema = func_005ADCA0(buf);
    return ring;
}
