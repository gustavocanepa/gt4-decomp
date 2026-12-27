/* The oldest ready frame of the ring: null without a semaphore or when func_00564840 finds no ready frame, else
   frames + readIndex * frameSize, read under the ring's lock. func_00564840 is declared
   throw(): otherwise reorg sees $v0 live after the first test and annuls its slot (beql). */
#include "libstream/frame_ring.h"

extern "C" int func_00564840(FrameRing *) throw();
extern "C" int func_005ADCE0(int), func_005ADCC0(int);

extern "C" char *func_00564990(FrameRing *ring) {
    if (ring->freeSema == -1 || func_00564840(ring)) return 0;
    func_005ADCE0(ring->lockSema);
    char *frame = ring->frames + ring->readIndex * ring->frameSize;
    func_005ADCC0(ring->lockSema);
    return frame;
}
