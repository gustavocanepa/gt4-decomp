/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Samples one MCU of an RGB image (3 bytes per pixel, width x height) into the encoder's three
 * component planes as signed Y, Cb and Cr values (15-bit fixed-point BT.601 weights; Y is
 * shifted down by 128). For component c, the MCU at (x0, y0) is split into comp[c].h x
 * comp[c].v blocks of 8x8 samples; samples step hmax/h pixels across and vmax/v pixels down.
 * Rows at or below the image height use the last row, columns greater than the width use
 * column width-1 (column == width is not clamped in the original; the buffer padding
 * assumption requires verification for a native port). Samples are written consecutively,
 * block by block, to plane[c]. */
struct JpegRgbImage { int width, height; unsigned char *rgb; };
struct Component { int h, v; };
struct JpegBlockEncoder {
    int state;
    int error;
    int ready;
    Component comp[3];
    int hmax, hmin;
    int vmax, vmin;
    char pad34[0x734 - 0x34];
    int *plane[3];
};
extern "C" void func_00471170(JpegBlockEncoder *e, JpegRgbImage *img, int x0, int y0) {
    int c, by, bx;
    for (c = 0; c < 3; c++) {
        Component *cp = &e->comp[c];
        int nh = cp->h;
        int nv = cp->v;
        int dx = e->hmax / nh;
        int dy = e->vmax / nv;
        int *out = e->plane[c];
        for (by = 0; by < nv; by++) {
            int y = y0 + by * dy * 8;
            int yend = y + dy * 8;
            for (bx = 0; bx < nh; bx++) {
                int x = x0 + bx * dx * 8;
                int xend = x + dx * 8;
                int w = img->width;
                int h = img->height;
                unsigned char *rgb = img->rgb;
                int xx, yy;
                int row, pix;
                int r, g, b;
                switch (c) {
                case 0:
                    for (yy = y; yy < yend; yy += dy) {
                        row = yy;
                        if (yy >= h) row = h - 1;
                        row *= w;
                        for (xx = x; xx < xend; xx += dx) {
                            pix = xx;
                            if (xx > w) pix = w - 1;
                            pix += row;
                            r = rgb[pix * 3];
                            g = rgb[pix * 3 + 1];
                            b = rgb[pix * 3 + 2];
                            *out++ = ((r * 0x2645 + g * 0x4B22 + b * 0xE97) >> 15) - 128;
                        }
                    }
                    break;
                case 1:
                    for (yy = y; yy < yend; yy += dy) {
                        row = yy;
                        if (yy >= h) row = h - 1;
                        row *= w;
                        for (xx = x; xx < xend; xx += dx) {
                            pix = xx;
                            if (xx > w) pix = w - 1;
                            pix += row;
                            r = rgb[pix * 3];
                            g = rgb[pix * 3 + 1];
                            b = rgb[pix * 3 + 2];
                            *out++ = ((-(r * 0x1597) - g * 0x2A68 + (b << 14) + 0x800000) >> 15) - 256;
                        }
                    }
                    break;
                case 2:
                    for (yy = y; yy < yend; yy += dy) {
                        row = yy;
                        if (yy >= h) row = h - 1;
                        row *= w;
                        for (xx = x; xx < xend; xx += dx) {
                            pix = xx;
                            if (xx > w) pix = w - 1;
                            pix += row;
                            r = rgb[pix * 3];
                            g = rgb[pix * 3 + 1];
                            b = rgb[pix * 3 + 2];
                            *out++ = (((r << 14) - g * 0x3597 - b * 0xA68 + 0x800000) >> 15) - 256;
                        }
                    }
                    break;
                }
            }
        }
    }
}
