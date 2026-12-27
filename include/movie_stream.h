#ifndef MOVIE_STREAM_H
#define MOVIE_STREAM_H

/* The movie player's stream object (D_00618E40), as far as func_001FDE68 and func_001FE018 use it. Names are inferred;
 * the end of the object is not known. */

typedef unsigned int movie_u128 __attribute__((mode(TI)));

struct MovieStream {
    char pad0[0x84];
    movie_u128 *latest;     /* 0x84: last frame the decoder returned */
    movie_u128 *shown;      /* 0x88: frame that func_001FD968 and others upload */
    int repeated;           /* 0x8C: the decoder had no new frame */
    int width;              /* 0x90: with an alpha picture, twice the width of the colour picture */
    int height;             /* 0x94 */
    char pad98[0xA4 - 0x98];
    int frameCount;         /* 0xA4 */
    int unkA8;
    int unkAC;
    int expandAlpha;        /* 0xB0: set by the script method MMovieFace::expandAlpha; an alpha picture follows the colour picture */
    void *decoder;          /* 0xB4 */
};

typedef char MovieStreamLatestCheck[(unsigned)&((MovieStream *)0)->latest == 0x84 ? 1 : -1];
typedef char MovieStreamWidthCheck[(unsigned)&((MovieStream *)0)->width == 0x90 ? 1 : -1];
typedef char MovieStreamDecoderCheck[(unsigned)&((MovieStream *)0)->decoder == 0xB4 ? 1 : -1];

/* Fills in the alpha of one field of the frame at `image`, which is 16-byte aligned. */
extern "C" void func_001FDE68(MovieStream *self, movie_u128 *image) throw();

#endif
