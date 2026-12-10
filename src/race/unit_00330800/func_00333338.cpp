/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Transposes a width x rows x depth byte image through the block buffer of `work` in column
   strips of at most `strip` bytes: each strip is gathered column by column into the buffer and
   scattered back row-major. The element copy is a functor passed by value (its operator() makes
   the parameter addressable: the byte stored to the stack at entry). */
typedef int s32; typedef unsigned char u8;
struct Work { s32 f0; u8 *buffer; };
struct Copy {
    void operator()(u8 &dst, const u8 &src) const { dst = src; }
};
extern "C" void func_00333338(u8 *image, s32 width, s32 rows, s32 depth, s32 strip, Work *work, Copy copy) {
    s32 stride = width * rows;
    s32 x;
    if (width < strip) strip = width;

    x = 0;
    if (width > 0) {
        do {
            s32 left = width - x;
            u8 *base = work->buffer;
            s32 step = (strip < left) ? strip : left;
            u8 *dst = base;
            if (rows > 0) {
                s32 column = x;
                s32 row = rows;
                do {
                    u8 *src = image + column;
                    if (depth > 0) {
                        s32 k = depth;
                        do {
                            copy(*dst, *src);
                            src += stride;
                            k -= 1;
                            dst += step;
                        } while (k != 0);
                    }
                    row -= 1;
                    column += width;
                } while (row != 0);
                base = work->buffer;
            }
            s32 count = rows * depth;
            u8 *from = base;
            u8 *to = image + x;
            if (count > 0) {
                s32 k = count;
                do {
                    copy(*to, *from);
                    from += step;
                    k -= 1;
                    to += width;
                } while (k != 0);
            }
            x += strip;
        } while (x < width);
    }
}
