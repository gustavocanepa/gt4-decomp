#include "libstream/frame_ring.h"

extern "C" s32 D_0064C4C4;

extern "C" char *func_0054FD48(PictureStream *stream) {
    if (D_0064C4C4 == 0) return 0;
    return func_00564990(stream->ring);
}
