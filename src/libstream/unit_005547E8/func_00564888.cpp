/* Waits until the ring has a free frame (or is shut down) and returns the frame to write next. */
#include "libstream/frame_ring.h"

extern "C" int func_005ADCE0(int sema);
extern "C" int func_005ADCC0(int sema);
extern "C" int func_005647F0(FrameRing *ring);

extern "C" char *func_00564888(FrameRing *ring) {
    do {
        if (ring->freeSema != -1)
            func_005ADCE0(ring->freeSema);
    } while (ring->freeSema != -1 && func_005647F0(ring));
    func_005ADCE0(ring->lockSema);
    char *frame = ring->frames + ring->writeIndex * ring->frameSize;
    func_005ADCC0(ring->lockSema);
    return frame;
}
