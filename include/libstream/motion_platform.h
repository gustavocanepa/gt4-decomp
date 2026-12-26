#ifndef LIBSTREAM_MOTION_PLATFORM_H
#define LIBSTREAM_MOTION_PLATFORM_H

#include "types.h"

/* Six-legged motion platform driven over a serial line (func_00557838 parses its replies,
 * func_005570E0 solves the leg lengths). Type and member names are inferred. */

struct PlatformPoint {
    double x, y, z;
};

struct MotionPlatform {
    s32 id;                       /* 0x000 port */
    u8 line[0x40];                /* 0x004 reply being received */
    u8 *wp;                       /* 0x044 write position in line */
    char message[0x40];           /* 0x048 last command sent */
    struct PlatformPoint base[6]; /* 0x088 leg ends that move with the pose */
    struct PlatformPoint top[6];  /* 0x118 fixed leg ends */
    double hist[4][6];            /* 0x1A8 previous length and command, then the new ones */
    s32 values[6];                /* 0x268 leg values reported by the platform */
    s32 ready;                    /* 0x280 geometry has been set up */
    s32 connected;                /* 0x284 the port was found */
    s32 handle;                   /* 0x288 worker semaphore */
    s32 stop;                     /* 0x28C loop termination flag */
    void (*callback)(void *);      /* 0x290 set by func_00557A70, with its argument */
    void *callbackArg;            /* 0x294 */
};

/* Position and three angles, in the order func_005570E0 reads them. */
struct PlatformPose {
    double x, y, z;
    double a, b, c;
};

/* The original EE layout uses 32-bit pointers and 64-bit coordinates. */
typedef char MotionPlatformSizeCheck[sizeof(struct MotionPlatform) == 0x298 ? 1 : -1];
typedef char PlatformPoseSizeCheck[sizeof(struct PlatformPose) == 0x30 ? 1 : -1];

#endif /* LIBSTREAM_MOTION_PLATFORM_H */
