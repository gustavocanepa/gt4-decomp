/* Picture callback of the decoder: converts the decoded macroblocks to 32-bit pixels in the next free frame and marks
 * that frame ready. */
#include "libstream/frame_ring.h"

s32 func_00562A70(char *dst, char *src, s32 macroblocks);
void func_00564910(FrameRing *ring);

s32 func_0054FA48(PictureStream *stream, char *decoded) {
    func_00562A70(func_00564888(stream->ring), decoded, stream->macroblocks);
    func_00564910(stream->ring);
    return 0;
}
