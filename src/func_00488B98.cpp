/* compiler: ee-gcc2.96-no-strict-aliasing */
// Align two oriented frames. The cross products define their normals. After
// aligning the normals, rotate around the target normal to align the first axes.
extern "C" void func_004887D8(float *, float *, float *) throw();
extern "C" void func_00487830(float *, const float *, float) throw();
extern "C" void func_00486FF8(float *, float *, float *) throw();
extern "C" void func_00488948(float *, float *, float *) throw();
extern "C" void func_004878C0(float *, float *, float) throw();
extern "C" float func_0059D2A0(float);

extern "C" void func_0048D4C0(float *, const float *, const float *);

static inline float reciprocalSqrt(float x) {
    float r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(1.0f), "f"(x));
    return r;
}
static inline float fmaxs(float a, float b) {
    float r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline float fmins(float a, float b) {
    float r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline float dot3(const float *a, const float *b) {
    const float &x = b[0], &y = b[1], &z = b[2];
    float bx = x, ax = a[0];
    float by = y, ay = a[1];
    float bz = z, az = a[2];
    return ax * bx + ay * by + az * bz;
}
extern "C" void func_00488B98(float *rotation, float *sourceFirst, float *sourceSecond, float *targetFirst, float *targetSecond) {
    float sourceNormal[4] __attribute__((aligned(16)));
    float targetNormal[4] __attribute__((aligned(16)));
    float cross[4] __attribute__((aligned(16)));
    float rotated[4] __attribute__((aligned(16)));
    // Both addresses are passed to multiple vector routines. Each backing
    // array has the 16-byte alignment of the packed-vector ABI.
    float *normal = targetNormal;
    float *crossProduct = cross;
    func_0048D4C0(sourceNormal, sourceFirst, sourceSecond);
    func_0048D4C0(normal, targetFirst, targetSecond);

    float inverseSourceLength = reciprocalSqrt(sourceNormal[0] * sourceNormal[0] + sourceNormal[1] * sourceNormal[1] + sourceNormal[2] * sourceNormal[2]);
    sourceNormal[0] *= inverseSourceLength;
    sourceNormal[1] *= inverseSourceLength;
    sourceNormal[2] *= inverseSourceLength;
    float inverseTargetLength = reciprocalSqrt(normal[0] * normal[0] + targetNormal[1] * targetNormal[1] + targetNormal[2] * targetNormal[2]);
    normal[0] *= inverseTargetLength;
    targetNormal[1] *= inverseTargetLength;
    targetNormal[2] *= inverseTargetLength;

    if (dot3(sourceNormal, normal) > -0.5f) {
        func_004887D8(rotation, sourceNormal, normal);
    } else {
        func_00487830(rotation, sourceFirst, 0x1.921fb4p+0f);
        func_00486FF8(rotation, crossProduct, sourceNormal);
        func_00488948(rotation, crossProduct, normal);
    }

    float *direction = rotated;
    func_00486FF8(rotation, direction, sourceFirst);
    float cosine = fmins(fmaxs(dot3(direction, targetFirst), -1.0f), 1.0f);
    float angle = 0x1.921fb4p+0f - func_0059D2A0(cosine);
    func_0048D4C0(crossProduct, direction, targetFirst);
    float crossX = crossProduct[0], normalX = normal[0];
    float crossY = cross[1], normalY = targetNormal[1];
    float crossZ = cross[2], normalZ = targetNormal[2];
    float facing = normalX * crossX + normalY * crossY + normalZ * crossZ;
    // The cross product supplies the orientation lost by the inverse cosine.
    if (facing < 0.0f)
        angle = 0x1.921fb4p+2f - angle;
    func_004878C0(rotation, normal, angle);
}
