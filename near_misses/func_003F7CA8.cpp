/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 8 of 94 instructions differ (reported by contributor). Not part of the build. */
/*
 * func_003F7CA8: steering angle of wheel i, called for each wheel by func_003F7EA8. Front-steered wheels
 * (steer > 0) take the input angle; rear-steered wheels (steer < 0) take -angle * rearRatio when the car's
 * rear steering mode is 1 and 0 otherwise. A steered wheel on side 0 or 1 is scaled by ratio[side] for a
 * positive input angle and by ratio[1 - side] for a negative one. The axle's fixed offset is then subtracted
 * on side 0 and added on side 1. The second argument is not used. Names are inferred.
 */
#include "types.h"

struct Axles {
    u8 type;
    u8 count;
    char pad2[0x14 - 0x2];
    u8 axle[4];
    char pad18[0x1C - 0x18];
    u8 side[4];
    char pad20[0x3C - 0x20];
    s8 steer[4];

    bool steersFront(s32 i) const { if (i >= count) return false; return steer[i] > 0; }
    bool steersRear(s32 i) const { if (i >= count) return false; return steer[i] < 0; }
    s32 axleOf(s32 i) const { if (i >= count) return 0; return axle[i]; }
};
struct Param {
    char pad0[0x10C];
    f32 ratio[2];
    char pad114[0x1008 - 0x114];
    f32 offset[4];
    char pad1018[0x10CC - 0x1018];
    f32 rearRatio;
    u8 rearSteer;

    bool hasRearSteer() const { if (rearSteer != 1) return false; return true; }
    f32 rearAngle(f32 angle) const { f32 rear = 0.0f; if (hasRearSteer()) rear = -angle * rearRatio; return rear; }
};

extern "C" Axles *func_00359510(Param *);

extern "C" f32 func_003F7CA8(f32 angle, f32, Param *param, s32 i) {
    Axles *axles = func_00359510(param);
    f32 result = 0.0f;
    if (axles->steersFront(i)) {
        u32 side = axles->side[i];
        result = angle;
        if (side < 2) {
            if (angle >= 0.0f) result *= param->ratio[side];
            else result *= param->ratio[1 - side];
        }
    } else if (axles->steersRear(i)) {
        f32 rear = param->rearAngle(angle);
        if (param->hasRearSteer()) {
            u32 side = axles->side[i];
            if (side < 2) {
                if (angle >= 0.0f) rear *= param->ratio[side];
                else rear *= param->ratio[1 - side];
            }
        }
        result = rear;
    }
    s32 side = axles->side[i];
    f32 offset = param->offset[axles->axleOf(i)];
    if (side == 0) result -= offset;
    else if (side == 1) result += offset;
    return result;
}
