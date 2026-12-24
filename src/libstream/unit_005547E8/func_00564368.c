/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Reads the macroblock modes of one macroblock, modelled on the MPEG Software
   Simulation Group's mpeg2decode macroblock_modes() (getpic.c) without the
   spatial scalability weights: macroblock_type from func_005684E0, the
   frame/field motion type (2 bits, or MC_FRAME for frame pictures with
   frame_pred_frame_dct), the motion vector count, format, dual-prime and
   field-vector scale flags derived from it, and the frame/field DCT type
   (1 bit). Always returns 0. */

/* Dual-prime state read by the motion vector decoder (func_005687A0). */
typedef struct Dmv {
    int on;                              /* 0x00 */
    int dmvector[2];                     /* 0x04 */
} Dmv;

/* How the motion vectors of a macroblock are coded (tables 6-17 and 6-18). */
typedef struct VectorFormat {
    int mvscale;                         /* 0x00 */
    int mv_format;                       /* 0x04 */
    int motion_vector_count;             /* 0x08 */
} VectorFormat;

/* Per-macroblock prediction state (func_00563F98's mb). */
typedef struct MacroblockState {
    VectorFormat format;                 /* 0x00 */
    int motion_type;                     /* 0x0C */
    int stwtype;                         /* 0x10 */
    Dmv dmv;                             /* 0x14 */
    int unknown20[4];                    /* 0x20 */
    int PMV[2][2][2];                    /* 0x30 */
    int motion_vertical_field_select[2][2]; /* 0x50 */
} MacroblockState;

#define MACROBLOCK_INTRA 1
#define MACROBLOCK_PATTERN 2
#define MACROBLOCK_MOTION_BACKWARD 4
#define MACROBLOCK_MOTION_FORWARD 8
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

static __inline__ void macroblock_modes(int *pmb_type, int *pmotion_type, VectorFormat *format,
                                        Dmv *dmv, int *pdct_type)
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

int func_00564368(int *macroblock_type, int *dct_type, MacroblockState *mb)
{
    macroblock_modes(macroblock_type, &mb->motion_type, &mb->format, &mb->dmv, dct_type);
    return 0;
}
