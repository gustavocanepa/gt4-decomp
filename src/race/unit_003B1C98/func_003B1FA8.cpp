/* compiler: ee-gcc2.96-no-strict-aliasing */
// Build the steering rotation from the wheel normal and transform the model
// offset with its reflected axis. The crew and geometry layouts are partial.
struct Vec {
    float x, y, z;
    void set(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
} __attribute__((aligned(16)));
struct Quaternion { float x, y, z, w; } __attribute__((aligned(16)));

struct Crew {
    char unknown[8];
    int matrixValid;
    float pitch, yaw, matrix[16];
};

struct GeometryInfo {
    char unknown[0x58];
    float x, y, z, scale;
};

// Vtable prefix shared with the posture setup in func_003B2708.
class CarGeometry {
public:
    virtual int GetNumCrew() const;
    virtual float GetSeatPosition_X(float) const;
    virtual float GetSeatPosition_Y(float) const;
    virtual float GetSeatPosition_Z(float) const;
    virtual float GetOppositeSeatPosition_X(float) const;
    virtual float GetOppositeSeatPosition_Y(float) const;
    virtual float GetOppositeSeatPosition_Z(float) const;
    virtual float GetStepPosition_X(int, float) const;
    virtual float GetStepPosition_Y(int, float) const;
    virtual float GetStepPosition_Z(int, float) const;
    virtual float GetSteeringWheelCenter_X(float) const;
    virtual float GetSteeringWheelCenter_Y(float) const;
    virtual float GetSteeringWheelCenter_Z(float) const;
    virtual float GetSteeringWheelNormal_X(float) const;
    virtual float GetSteeringWheelNormal_Y(float) const;
    virtual float GetSteeringWheelNormal_Z(float) const;
};

extern "C" GeometryInfo *race__adjustArg0By0x10ToReadWordAt0x50Via0x8OrZero(CarGeometry *);
extern "C" void func_00487830(Quaternion *, const Vec *, float);
extern "C" void func_00421D30(const Quaternion *, float *, float, float, float);
extern "C" void Numerical_Math__Quaternion__rotate(Vec *, const Quaternion *, const Vec *);

// Stack layout indicates separate 16-byte-aligned samples for the two rotations.
// The original angle type name is unknown.
struct Angle {
    float value;
} __attribute__((aligned(16)));

extern "C" void func_003B1FA8(Crew *crew, CarGeometry *geo,
                             float *outX, float *outY, float *outZ)
{
    Quaternion rotation;
    Vec axis;
    Angle modelPitch, mirroredPitch;
    Vec offset;
    GeometryInfo *info = race__adjustArg0By0x10ToReadWordAt0x50Via0x8OrZero(geo);

    float x = geo->GetSteeringWheelNormal_X(0.0f);
    float y = geo->GetSteeringWheelNormal_Y(0.0f);
    float z = geo->GetSteeringWheelNormal_Z(0.0f);
    float pitch = crew->pitch;
    Vec *normal = &axis;
    normal->set(x, y, z);
    modelPitch.value = pitch;
    func_00487830(&rotation, normal, modelPitch.value);
    func_00421D30(&rotation, crew->matrix, 0.0f, 0.0f, 0.0f);

    // Reflect the axis and pivot in X and Z for the second rotation.
    x = -geo->GetSteeringWheelNormal_X(0.0f);
    y = geo->GetSteeringWheelNormal_Y(0.0f);
    z = -geo->GetSteeringWheelNormal_Z(0.0f);
    normal->x = x;
    pitch = crew->pitch;
    normal->y = y;
    mirroredPitch.value = pitch;
    normal->z = z;
    func_00487830(&rotation, normal, mirroredPitch.value);
    Vec *delta = &offset;
    delta->set(-info->x, info->y, -info->z);
    Numerical_Math__Quaternion__rotate(normal, &rotation, delta);

    float dx = normal->x + info->x;
    float dy = normal->y;
    float dz = normal->z;
    *outX = dx * info->scale;
    *outY = (dy - info->y) * info->scale;
    *outZ = (dz + info->z) * info->scale;
    crew->pitch = 0.0f;
    crew->matrixValid = 1;
}
