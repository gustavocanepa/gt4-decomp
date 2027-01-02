#include "types.h"

void func_00568B40(u8 *dst, const u8 *ref, int x, int y, int dx, int dy, int average);
void func_005692C0(u8 *dst, const u8 *ref, int x, int y, int dx, int dy, int average);
void func_00569938(unsigned char *workspace, const unsigned char *reference, int x, int y, int dx, int dy);

extern u8 *D_00655348;  /* workspace of reference pixels, filled by func_00569938 */
extern u8 *D_0065534C;  /* the predicted macroblock: 16x16 luma, then 8x8 Cb and 8x8 Cr */

/* MPEG motion compensation of one macroblock: fetch the reference pixels, then predict luma, Cb and Cr.
 * The chroma blocks use half the position and half the vector. */
void func_00568A38(const u8 *reference, int x, int y, int dx, int dy, int average) {
    int chromaX, chromaY, chromaDx, chromaDy;

    func_00569938(D_00655348, reference, x, y, dx, dy);
    chromaY = y >> 1;
    chromaDx = dx >> 1;
    chromaDy = dy >> 1;
    chromaX = x >> 1;
    func_00568B40(D_0065534C, D_00655348, x, y, dx, dy, average);
    func_005692C0(D_0065534C + 0x100, D_00655348 + 0x400, chromaX, chromaY, chromaDx, chromaDy, average);
    func_005692C0(D_0065534C + 0x140, D_00655348 + 0x500, chromaX, chromaY, chromaDx, chromaDy, average);
}
