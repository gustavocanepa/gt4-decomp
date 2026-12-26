#ifndef LIBSTREAM_MPEG_MACROBLOCK_H
#define LIBSTREAM_MPEG_MACROBLOCK_H

/* Dual-prime state: whether the macroblock uses dual-prime prediction, and its two deltas. */
typedef struct MpegDualPrime {
    int on;                                 /* 0x00 */
    int dmvector[2];                        /* 0x04 */
} MpegDualPrime;

/* How the motion vectors of a macroblock are coded (MPEG-2 tables 6-17 and 6-18). */
typedef struct MpegVectorFormat {
    int mvscale;                            /* 0x00: vertical components count field lines */
    int mv_format;                          /* 0x04 */
    int motion_vector_count;                /* 0x08 */
} MpegVectorFormat;

/* Prediction state of one macroblock. func_00564368 fills in its modes, func_005686B0 and
 * func_005687A0 its motion vectors, and func_00568940 predicts from it. Names follow the MPEG-2
 * standard and are inferred; the use of 0x20 is not known. */
typedef struct MpegMacroblockState {
    MpegVectorFormat format;                /* 0x00 */
    int motion_type;                        /* 0x0C */
    int stwtype;                            /* 0x10 */
    MpegDualPrime dmv;                      /* 0x14 */
    int unknown20[4];                       /* 0x20 */
    int PMV[2][2][2];                       /* 0x30: [vector][forward, backward][x, y] */
    int motion_vertical_field_select[2][2]; /* 0x50 */
} MpegMacroblockState;

typedef char MpegDualPrimeSizeCheck[sizeof(MpegDualPrime) == 0x0C ? 1 : -1];
typedef char MpegVectorFormatSizeCheck[sizeof(MpegVectorFormat) == 0x0C ? 1 : -1];
typedef char MpegMacroblockStateSizeCheck[sizeof(MpegMacroblockState) == 0x60 ? 1 : -1];

#define MACROBLOCK_INTRA 1
#define MACROBLOCK_PATTERN 2
#define MACROBLOCK_MOTION_BACKWARD 4
#define MACROBLOCK_MOTION_FORWARD 8

#endif
