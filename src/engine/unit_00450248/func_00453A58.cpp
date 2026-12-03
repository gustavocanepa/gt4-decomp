/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"

// Provisional layout: four consecutive pairs of floats, eight bytes per vertex.
// A single-level aggregate preserves the compiler's original scheduling.
struct DrawQuad00453A58 {
    float x0, y0;
    float x1, y1;
    float x2, y2;
    float x3, y3;
};

extern "C" void func_0057D8A0(float angle, float *sine, float *cosine);
extern "C" void func_0049B540(int count, DrawQuad00453A58 *positions,
                              DrawQuad00453A58 *texCoords, int colorArray);

extern "C" void func_00453A58(float angle, float size, float uvExtent, float yOffset) {
    float sine, cosine;
    DrawQuad00453A58 positions;
    float halfSize = size * 0.5f;
    func_0057D8A0(angle, &sine, &cosine);
    sine *= halfSize;
    cosine *= halfSize;

    float sum = cosine + sine;
    float difference = cosine - sine;
    float x0 = halfSize - difference;
    float x3 = halfSize - sum;
    float x1 = halfSize + sum;
    float x2 = halfSize + difference;

    // Preserve the original coordinate pairing and floating-point evaluation order.
    DrawQuad00453A58 texCoords = {
        x0, size + (x3 + x3) + yOffset,
        x1, size + (x0 + x0) + yOffset,
        x2, size + (x1 + x1) + yOffset,
        x3, size + (x2 + x2) + yOffset
    };
    positions = texCoords;

    // Reuse the temporary as the four texture-coordinate pairs.
    texCoords.x1 = uvExtent;
    texCoords.x2 = uvExtent;
    texCoords.y2 = uvExtent;
    texCoords.y3 = uvExtent;
    texCoords.x0 = 0;
    texCoords.y0 = 0;
    texCoords.y1 = 0;
    texCoords.x3 = 0;
    func_0049B540(4, &positions, &texCoords, 0);
}
