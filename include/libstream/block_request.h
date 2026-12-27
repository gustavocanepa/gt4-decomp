#ifndef LIBSTREAM_BLOCK_REQUEST_H
#define LIBSTREAM_BLOCK_REQUEST_H

/* Parameters func_00563F98 hands to func_00568248, which has the IPU decode the blocks of one
 * macroblock. The names of the fields from 0x14 to 0x20 follow the IPU_CTRL bits they set. */
struct BlockRequest {
    unsigned char *blocks;               /* 0x00 */
    int macroblock_type;                 /* 0x04 */
    int picture_coding_type;             /* 0x08 */
    int dct_type;                        /* 0x0C */
    int quantizer_scale;                 /* 0x10 */
    int alternate_scan;                  /* 0x14 */
    int intra_dc_precision;              /* 0x18 */
    int intra_vlc_format;                /* 0x1C */
    int q_scale_type;                    /* 0x20 */
    int reset_dc_predictors;             /* 0x24 */
};
typedef char BlockRequestSizeCheck[sizeof(BlockRequest) == 0x28 ? 1 : -1];

/* 0: decoded, 1: start code, 2: no coded blocks, 3: decoding error. */
extern "C" int func_00568248(BlockRequest *request);

#endif
