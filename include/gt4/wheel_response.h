#ifndef GT4_WHEEL_RESPONSE_H
#define GT4_WHEEL_RESPONSE_H

#include "types.h"

// Provisional views of the packed contact-response data and decoded tables.
// Layouts verified at 00366B28, 00366BC8, 00366CD8, 00366D68 and 00367148.
typedef struct WheelSpeedResponse WheelSpeedResponse;
typedef struct WheelResponseTable WheelResponseTable;
typedef struct WheelResponseCurve WheelResponseCurve;
typedef struct PackedWheelTuning PackedWheelTuning;
typedef struct PackedWheelSpeedResponse PackedWheelSpeedResponse;
typedef struct PackedWheelResponse PackedWheelResponse;
typedef struct WheelResponseTail WheelResponseTail;
struct WheelResponseTail {
    u8 curvePoints[3][4];
    u8 amplitude, negativeAmplitude, positiveAmplitude, secondInputMode;
    u8 coefficients[8];
};

struct PackedWheelResponse {
    u8 firstInputMode;
    u8 pointCount, negativeCount, positiveCount;
    u8 curvePoints[3][4];
    WheelResponseTail tail;
};

struct PackedWheelSpeedResponse {
    u8 otherTuning[0x20];
    u8 scale, lowSpeed, lowValue, highSpeed, highValue;
    u8 otherTuningAfterSpeed[5];
};

struct PackedWheelTuning {
    PackedWheelResponse first[4], second[4], third[4];
    PackedWheelSpeedResponse special;
};

struct WheelResponseCurve { s16 count; f32 *x, *y; };

struct WheelResponseTable {
    f32 firstX[4], firstY[4];
    WheelResponseCurve first;
    f32 secondX[8], secondY[8];
    WheelResponseCurve second;
    f32 base, threshold, slope;
};

// The consumer uses five floats; the mapped BSS storage includes four trailing bytes.
struct WheelSpeedResponse {
    f32 scale, lowSpeed, lowValue, highSpeed, highValue;
    u8 unknown14[4];
};

#ifdef __cplusplus
extern "C" {
#endif
/* D_006224B0 is a prefix view into the mapped data at D_006224A0 + 0x10. */
extern PackedWheelTuning D_006224B0;
extern WheelResponseTable D_00843A20[4], D_00843C30[4], D_00843E40[4];
extern WheelSpeedResponse D_00844050;

void func_00366B28(WheelResponseTable *, PackedWheelResponse *, int, f32, f32);
int func_00366BC8(WheelResponseTable *, PackedWheelResponse *, int, f32, f32, f32);
void func_00366CD8(WheelResponseTable *, PackedWheelResponse *);
void func_00366D68(void);
f32 func_00359830(WheelResponseCurve *, f32);
#ifdef __cplusplus
}
#endif
#endif
