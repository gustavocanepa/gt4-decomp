/* The oldest decoded frame of the movie decoder, or null when none is ready. */
#include "libstream/frame_ring.h"

struct MovieDecoder {
    char pad0[0x3E8];
    PictureStream *stream;
};

extern s32 D_0064C4B8;
extern s32 D_0064C4B0;

extern "C" char *func_0054EF70(MovieDecoder *self)
{
    if (D_0064C4B8 == 0 && D_0064C4B0 != 0) {
        return func_0054FD48(self->stream);
    }
    return 0;
}
