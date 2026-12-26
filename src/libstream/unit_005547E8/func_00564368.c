/* Adapted from macroblock_modes() of the MPEG Software Simulation Group's mpeg2decode (getpic.c).
 * licence: mpeg-ssg (see THIRD_PARTY.md; the notice of the original file follows) */

/* getpic.c, picture decoding                                               */

/* Copyright (C) 1996, MPEG Software Simulation Group. All Rights Reserved. */

/*
 * Disclaimer of Warranty
 *
 * These software programs are available to the user without any license fee or
 * royalty on an "as is" basis.  The MPEG Software Simulation Group disclaims
 * any and all warranties, whether express, implied, or statuary, including any
 * implied warranties or merchantability or of fitness for a particular
 * purpose.  In no event shall the copyright-holder be liable for any
 * incidental, punitive, or consequential damages of any kind whatsoever
 * arising from the use of these programs.
 *
 * This disclaimer of warranty extends to the user of these programs and user's
 * customers, employees, agents, transferees, successors, and assigns.
 *
 * The MPEG Software Simulation Group does not represent or warrant that the
 * programs furnished hereunder are free of infringement of any third-party
 * patents.
 *
 * Commercial implementations of MPEG-1 and MPEG-2 video, including shareware,
 * are subject to royalty fees to patent holders.  Many of these patents are
 * general enough such that they are unavoidable regardless of implementation
 * design.
 *
 */

/* Reads the modes of one macroblock: its type (func_005684E0), the frame/field motion type (2 bits, or
 * MC_FRAME for frame pictures with frame_pred_frame_dct), the vector count and format, the dual-prime and
 * field-vector scale flags that follow from it, and the frame/field DCT type (1 bit). Always returns 0.
 * Changes from the public source: no fault check, spatial scalability weights or concealment vectors; the motion
 * type starts at -39; the vector format and dual-prime results are written through struct pointers. */

#include "libstream/mpeg_macroblock.h"

#define FRAME_PICTURE 3
#define MC_FIELD 1
#define MC_FRAME 2
#define MC_16X8 2
#define MC_DMV 3
#define MV_FIELD 0
#define MV_FRAME 1
#define MC_NONE (-39)                    /* no motion vectors coded */

extern int D_00654DA0;                   /* picture_coding_type */
extern int D_00654DB8;                   /* picture_structure */
extern int D_00654DC0;                   /* frame_pred_frame_dct */

int func_005684E0(int picture_coding_type);
int func_00563158(int bits);

static __inline__ void macroblock_modes(int *pmb_type, int *pmotion_type, MpegVectorFormat *format,
                                        MpegDualPrime *dmv, int *pdct_type)
{
    int mb_type;
    int motion_type = MC_NONE;
    int motion_vector_count, mv_format, dual_prime, mvscale;
    int dct_type;

    mb_type = func_005684E0(D_00654DA0);

    /* frame/field motion type */
    if (mb_type & (MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD)) {
        if (D_00654DB8 == FRAME_PICTURE)
            motion_type = D_00654DC0 ? MC_FRAME : func_00563158(2);
        else
            motion_type = func_00563158(2);
    }

    /* motion_vector_count, mv_format and dmv (tables 6-17, 6-18) */
    if (D_00654DB8 == FRAME_PICTURE) {
        motion_vector_count = (motion_type == MC_FIELD) ? 2 : 1;
        if (motion_type == MC_FRAME)
            mv_format = MV_FRAME;
        else
            mv_format = MV_FIELD;
    } else {
        motion_vector_count = (motion_type == MC_16X8) ? 2 : 1;
        mv_format = MV_FIELD;
    }

    dual_prime = (motion_type == MC_DMV);

    mvscale = (mv_format == MV_FIELD) && (D_00654DB8 == FRAME_PICTURE);

    /* frame/field DCT type */
    dct_type = (D_00654DB8 == FRAME_PICTURE)
               && (!D_00654DC0)
               && (mb_type & (MACROBLOCK_PATTERN | MACROBLOCK_INTRA))
               ? func_00563158(1)
               : 0;

    *pmb_type = mb_type;
    *pdct_type = dct_type;
    *pmotion_type = motion_type;
    format->motion_vector_count = motion_vector_count;
    format->mv_format = mv_format;
    format->mvscale = mvscale;
    dmv->on = dual_prime;
}

int func_00564368(int *macroblock_type, int *dct_type, MpegMacroblockState *mb)
{
    macroblock_modes(macroblock_type, &mb->motion_type, &mb->format, &mb->dmv, dct_type);
    return 0;
}
