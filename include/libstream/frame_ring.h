#ifndef LIBSTREAM_FRAME_RING_H
#define LIBSTREAM_FRAME_RING_H

/* The movie decoder's ring of decoded frames. func_00564610 sets it up with two frames of width * height * 4 bytes,
 * the size given to the decoder's constructor. The frames lie in work buffer 6, which func_005632B8 sizes at
 * width * height * 8 and func_00562778 allocates at a multiple of 0x80. Names are inferred. */

#include "types.h"

typedef struct FrameRing {
    char *frames;
    s32 totalSize;              /* 0x04: frameSize * capacity */
    s32 frameSize;              /* 0x08 */
    s32 capacity;               /* 0x0C */
    s32 writeIndex;             /* 0x10 */
    s32 readIndex;              /* 0x14 */
    s32 ready;                  /* 0x18: frames written and not yet released */
    volatile s32 freeSema;      /* 0x1C: -1 when the ring is shut down */
    s32 lockSema;               /* 0x20 */
    s32 unk24;
    s32 unk28;
} FrameRing;

/* The decoder's picture stream, as far as the frame path uses it. */
typedef struct PictureStream {
    char pad0[0xC];
    FrameRing *ring;            /* 0x0C */
    char pad10[0x18 - 0x10];
    s32 width;                  /* 0x18: of the coded picture */
    s32 height;                 /* 0x1C */
    s32 macroblocks;            /* 0x20 */
} PictureStream;

typedef char FrameRingSizeCheck[sizeof(FrameRing) == 0x2C ? 1 : -1];
typedef char PictureStreamSizeCheck[sizeof(PictureStream) == 0x24 ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif
char *func_00564888(FrameRing *ring);           /* the frame to write next; waits for a free one */
char *func_00564990(FrameRing *ring);           /* the oldest ready frame, or null */
char *func_0054FD48(PictureStream *stream);     /* the same, or null when the stream is not running */
#ifdef __cplusplus
}
#endif

#endif
