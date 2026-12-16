// Class names come from RTTI. Field names are inferred from the direction
// setters (0039A530 through 0039A560) and the response calculation in 0039A5B8.
struct DirectivityMicrophoneBase {
    int directionMode;          // 1 applies the Z response on +Z, 2 on -Z
    float innerAngle;           // radians
    float outerAngle;           // innerAngle + transitionAngle
    float transitionAngle;
    float linearGain;
    float zOffset;              // added to |Z| when measuring the angle
    float zTransitionDistance;  // |Z| at the first peak of the sine response

    // ee-gcc 2.96 places the virtual table pointer at 0x1C (003935E0).
    virtual ~DirectivityMicrophoneBase();
};

// 00391AF0 indexes 0x2C-byte microphones. 0039A7A0 sets the distance
// response independently of the base class's directional response.
struct DirectivityMicrophone : DirectivityMicrophoneBase {
    int useRamp;
    float slope;
    float radius;
    virtual ~DirectivityMicrophone();
};

struct Position {
    float x, y, z;
};

extern "C" float func_0057D1F0(float); // sine
extern "C" float func_0057D2B8(float); // cosine

static inline float squareRoot(float value) {
    float result;
    __asm__("sqrt.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

extern "C" void func_0039A7B0(const DirectivityMicrophone *mic,
                              const Position *position,
                              float *distance, float *gain, float *sinWeight, float *cosWeight) {
    // The unit gain is a separate multiplier from the ramp's unit bias.
    float baseGain = 1.0f;
    float x = position->x;
    float xx = x * x;
    float z = position->z;
    float d = squareRoot(xx + z * z);

    // Inside the quarter-unit circle, shift Z by the shortfall and measure
    // again. Keep the subtraction first to preserve single-precision rounding.
    *distance = d;
    if (d < 0.25f) {
        z = (z - 0.25f) + d;
        *distance = squareRoot(xx + z * z);
    }

    float range = *distance;
    float factor;
    if (mic->useRamp) {
        range -= mic->radius;
        range = range > 0.0f ? range : 0.0f;
        range *= mic->slope;
        factor = 1.0f / (range + 1.0f);
    } else {
        factor = 32.0f / range;
    }
    *gain = baseGain * factor;

    // Map normalized X to a quarter turn. The caller applies the signs
    // to these weights using the direction and its previous flags.
    float angle = (x / *distance + 1.0f) * 0x1.921fb4p-1f;
    if (angle < 0.0f)
        angle = 0.0f;
    if (angle >= 0x1.921fb4p+0f)
        angle = 0x1.921fb4p+0f;
    *sinWeight = func_0057D1F0(angle);
    *cosWeight = func_0057D2B8(angle);
}
