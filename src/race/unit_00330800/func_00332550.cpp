/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Adjusts the current projection matrix for one tile of a tiled render.
 *
 * Sets the projection aspect, reads the matrix back, and shears its third
 * column by the tile's offsets: the centred x/y offsets are scaled by the
 * half-height of the view at the given distance (the caller scales the
 * distance by 1000) relative to the image width, reduced along the longer
 * image axis, divided by the depth (clamped to 10000 when below 0.1), and
 * combined with the doubled tile offsets. The matrix is written back and the
 * final x/y offsets are passed on.
 *
 * func_00334730 supplies the image aspect and tile offsets. The meanings
 * of the two camera parameters depth and halfWidth are inferred from their
 * use here. The matrix is a local snapshot of the four VU columns.
 */
struct Matrix {
    float column[4][4];
};

extern "C" void func_003326E8(float aspect);
extern "C" void func_004A7550(Matrix *out);
extern "C" void func_004A74B4(const Matrix *matrix);
extern "C" void func_004A7844(float x, float y, float z);

static inline float divideByRoot(float numerator, float radicand)
{
    float result;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(result) : "f"(numerator), "f"(radicand));
    return result;
}

// Adjust the current projection for one tile. The caller supplies centred
// offsets as fractions of the full image and scales the distance by 1000.
extern "C" void func_00332550(float depth, float halfWidth, float distance,
                             float aspect, float imageAspect, float x, float y,
                             float tileU, float tileV)
{
    Matrix projection;
    func_003326E8(aspect);
    func_004A7550(&projection);

    if (depth < 0.1f)
        depth = 10000.0f;

    float halfHeight = divideByRoot(distance * 0.001f, aspect * aspect + 1.0f) * 0.5f;
    float ratio = imageAspect / aspect;
    float scale = halfHeight * projection.column[1][1] / (halfWidth + halfWidth);
    x *= scale;
    y *= scale;

    // Reduce the displacement along the longer image axis relative to the view.
    if (ratio > 1.0f)
        x /= ratio;
    else
        y *= ratio;

    projection.column[2][0] += x / depth * projection.column[0][0] + (tileU + tileU);
    projection.column[2][1] += y / depth * projection.column[1][1] + (tileV + tileV);

    func_004A74B4(&projection);
    func_004A7844(x, y, 0.0f);
}
