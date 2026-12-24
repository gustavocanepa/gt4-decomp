/* compiler: ee-gcc2.96-no-strict-aliasing */
/* JPEG scan decode (inferred). Splits the image into MCUs of maxH x maxV blocks and sets up the block
 * decoder (func_0046F6F8: Huffman and quantisation tables of each component). For each MCU it decodes
 * every component (func_0046FA10) and converts the result into the RGB image (func_0046FFE8 for one
 * component, func_00470068 for colour), clearing the padding at the right and bottom edges
 * (func_0046D038). Restart markers (0xFFD0-0xFFD7) resynchronise the decoder: MCUs are skipped until
 * the expected one arrives. After an end-of-image marker (0xFFD9) the remaining MCUs are cleared.
 * Returns 1, or 0 on an error with the status set to 2 (setup), 4 (bad data) or 7 (bad marker). */
typedef int s32;

struct Bitstream { char data[0x2C]; };
struct HuffTable { s32 w[9]; };
struct QuantTable { s32 w[66]; };
struct Tile { s32 offset; s32 pitch; s32 pad; s32 x0; s32 y0; };
struct Component { s32 id; s32 h; s32 v; s32 quant; s32 dc; s32 ac; };
struct Frame { s32 width; s32 height; s32 components; s32 precision; char pad[0x10]; s32 restartInterval; };
struct JpegDecoder {
    char block[0xA80];          /* 0x000: block decoder state (func_0046FA10) */
    Bitstream stream;           /* 0xA80 */
    unsigned char *image;       /* 0xAAC */
    char padAB0[8];
    Frame frame;                /* 0xAB8 */
    char padADC[0xAF4 - 0xADC];
    Tile tiles[32];             /* 0xAF4 */
    char padD74[4];
    s32 tiled;                  /* 0xD78 */
    Component comps[3];         /* 0xD7C */
    s32 maxH;                   /* 0xDC4 */
    s32 maxV;                   /* 0xDC8 */
    s32 paddedWidth;            /* 0xDCC */
    s32 paddedHeight;           /* 0xDD0 */
    char padDD4[4];
    QuantTable quant[3];        /* 0xDD8 */
    HuffTable dcHuff[3];        /* 0x10F0 */
    HuffTable acHuff[3];        /* 0x115C */
};
struct JpegImage {
    s32 status;                 /* 0x000 */
    s32 failed;                 /* 0x004 */
    JpegDecoder decoder;        /* 0x008 */
};

extern "C" {
s32 func_0046F6F8(JpegDecoder *, Frame *, Component *, s32, s32, HuffTable *(*)[2], QuantTable **, Bitstream *);
s32 func_0046CFE8(s32 width, s32 x, s32 y, s32 tiled);
unsigned char *func_0046CFA8(unsigned char *image, Tile *tile, s32 x, s32 y) throw();
void func_0046D038(unsigned char *dst, s32 stride, s32 w, s32 h);
s32 func_0046FA10(JpegDecoder *, s32);
void func_0046FFE8(JpegDecoder *, unsigned char *, s32);
void func_00470068(JpegDecoder *, unsigned char *, s32);
s32 func_0046EA08(Bitstream *);
s32 func_0046EAC8(Bitstream *);
s32 func_0046D770(JpegImage *);
void func_0046F6C8(JpegDecoder *);
}

extern "C" s32 func_0046D100(JpegImage *self)
{
    s32 width = self->decoder.frame.width;
    s32 height = self->decoder.frame.height;
    if (self->failed)
        return 0;
    s32 cols = (((width + 7) >> 3) + self->decoder.maxH - 1) / self->decoder.maxH;
    s32 rows = (((height + 7) >> 3) + self->decoder.maxV - 1) / self->decoder.maxV;
    HuffTable *huff[3][2];
    QuantTable *quant[3];
    s32 i;
    for (i = 0; i < self->decoder.frame.components; i++) {
        huff[i][0] = &self->decoder.dcHuff[self->decoder.comps[i].dc];
        huff[i][1] = &self->decoder.acHuff[self->decoder.comps[i].ac];
        quant[i] = &self->decoder.quant[self->decoder.comps[i].quant];
    }
    Bitstream *stream = &self->decoder.stream;
    if (!func_0046F6F8(&self->decoder, &self->decoder.frame, self->decoder.comps, self->decoder.maxH, self->decoder.maxV, huff, quant, stream)) {
        self->status = 2;
        self->failed = 1;
        return 0;
    }
    s32 col;
    s32 row;
    s32 finished = 0;
    s32 paddedWidth = self->decoder.paddedWidth;
    s32 components = self->decoder.frame.components;
    s32 restartLeft = self->decoder.frame.restartInterval;
    s32 useRestart = restartLeft > 0;
    s32 nextRestart = 0;
    s32 expectedRestart = 0;
    s32 inSync = 1;
    s32 marker;
    s32 havePending = 0;
    s32 pending = 0;
    s32 result;
    for (row = 0; row < rows; row++) {
        s32 y = row * self->decoder.maxV * 8;
        for (col = 0; col < cols; col++) {
            s32 x = col * self->decoder.maxH * 8;
            Tile *tile = &self->decoder.tiles[func_0046CFE8(paddedWidth, x, y, self->decoder.tiled)];
            if (inSync) {
                if (finished) {
                    func_0046D038(func_0046CFA8(self->decoder.image, tile, x, y), tile->pitch,
                                  self->decoder.maxH * 8, self->decoder.maxV * 8);
                } else {
                    for (s32 c = 0; c < components; c++) {
                        result = func_0046FA10(&self->decoder, c);
                        if (result != 1)
                            goto decode_error;
                    }
                    if (components == 1)
                        func_0046FFE8(&self->decoder, func_0046CFA8(self->decoder.image, tile, x, y), tile->pitch);
                    else
                        func_00470068(&self->decoder, func_0046CFA8(self->decoder.image, tile, x, y), tile->pitch);
                }
                if (col == cols - 1)
                    func_0046D038(func_0046CFA8(self->decoder.image, tile, width, y), tile->pitch,
                                  paddedWidth - width, self->decoder.maxV * 8);
                if (finished)
                    continue;
                goto restart;
            decode_error:
                switch (result) {
                case 2:
                    if (havePending)
                        break;
                    marker = func_0046EA08(stream);
                    if (!func_0046D770(self))
                        return 0;
                    pending = marker;
                    havePending = 1;
                    switch (marker) {
                    case 0xFFD0 ... 0xFFD7:
                        inSync = 0;
                        break;
                    case 0xFFD9:
                        finished = 1;
                        func_0046D038(func_0046CFA8(self->decoder.image, tile, x, y), tile->pitch,
                                      self->decoder.maxH * 8, self->decoder.maxV * 8);
                        continue;
                    default:
                        self->status = 7;
                        self->failed = 1;
                        return 0;
                    }
                    break;
                case -2 ... -1:
                    self->status = 4;
                    self->failed = 1;
                    return 0;
                }
            }
        restart:
            if (useRestart) {
                s32 due = 0;
                if (--restartLeft <= 0) {
                    expectedRestart = nextRestart;
                    nextRestart = (nextRestart + 1) & 7;
                    due = 1;
                    restartLeft = self->decoder.frame.restartInterval;
                }
                if (due) {
                    if (!havePending) {
                        marker = func_0046EAC8(stream);
                        if (!func_0046D770(self))
                            return 0;
                        pending = marker;
                        havePending = 1;
                    } else {
                        marker = pending;
                    }
                    switch (marker) {
                    case 0xFFD0 ... 0xFFD7:
                        break;
                    case 0xFFD9:
                        finished = 1;
                        continue;
                    default:
                        self->status = 7;
                        self->failed = 1;
                        return 0;
                    }
                    if (expectedRestart == marker - 0xFFD0) {
                        inSync = 1;
                        havePending = 0;
                        func_0046F6C8(&self->decoder);
                    } else {
                        inSync = 0;
                    }
                }
            }
        }
        if (row == rows - 1) {
            if (self->decoder.tiled) {
                for (col = 0; col < paddedWidth; col += 512) {
                    Tile *tile = &self->decoder.tiles[func_0046CFE8(paddedWidth, col, y, self->decoder.tiled)];
                    func_0046D038(func_0046CFA8(self->decoder.image, tile, col, height), tile->pitch, tile->pitch,
                                  self->decoder.paddedHeight - height);
                }
            } else {
                func_0046D038(func_0046CFA8(self->decoder.image, self->decoder.tiles, 0, height), paddedWidth, paddedWidth,
                              self->decoder.paddedHeight - height);
            }
        }
    }
    return 1;
}
