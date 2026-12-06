// Expands three banks of four packed contact-response records for func_00367148.
// That routine selects the curves by wheel contact class. The three responses'
// physical meanings and the full tuning object's layout remain provisional.
// The final packed block is shared with func_0034F6A0, which reads through +0x29.
#include "gt4/wheel_response.h"

typedef char PackedRecordSizeCheck[sizeof(PackedWheelResponse) == 0x28 ? 1 : -1];
typedef char PackedPrefixSizeCheck[sizeof(PackedWheelTuning) == 0x20a ? 1 : -1];
typedef char ResponseTableSizeCheck[sizeof(WheelResponseTable) == 0x84 ? 1 : -1];
typedef char SpeedResponseSizeCheck[sizeof(WheelSpeedResponse) == 0x18 ? 1 : -1];


extern "C" {
void func_003FAA10(char *);
void func_0034F6A0(char *);
void *func_005A48D8(void *, int, unsigned int);
}

extern "C" void func_00366D68()
{
    PackedWheelTuning *tuning = &D_006224B0;
    func_003FAA10((char *)tuning);
    // Keep the table bases separate from the traversal cursors.
    WheelResponseTable *firstBank = D_00843A20;
    WheelResponseTable *secondBank = D_00843C30;
    WheelResponseTable *thirdBank = D_00843E40;
    const u8 *bank = (const u8 *)&D_006224B0 + sizeof(PackedWheelResponse) * 8;
    WheelResponseTable *third = thirdBank;
    WheelResponseTable *second = secondBank;
    WheelResponseTable *first = firstBank;
    // Byte offset of the third bank's WheelResponseTail, advanced once per record.
    int thirdTailOffset = 8 * sizeof(PackedWheelResponse) + 16;
    PackedWheelResponse *thirdRecord = (PackedWheelResponse *)bank;
    u8 *secondRecordBytes = (u8 *)tuning + sizeof(PackedWheelResponse) * 4;
    u8 *firstRecordBytes = (u8 *)tuning;
    // The other banks are addressed from the first record by their fixed 4-record strides.
    const u8 *firstGainPair = firstRecordBytes + 0x1e;
    const u8 *secondGainPair = firstRecordBytes + 0xbe;
    int remaining = 3;
    for (;;) {
        {
            func_005A48D8(first, 0, sizeof(*first));
            f32 firstStep = !firstRecordBytes[0x0] ? 0x1.c9870ap-9f : 0x1.c71c6ep-4f;
            func_00366B28(first, (PackedWheelResponse *)firstRecordBytes, 0, firstStep, firstRecordBytes[0x1c] / 2550.0f);
            f32 secondStep = !firstRecordBytes[0x1f] ? 0x1.010100p-8f : 0x1.c71c6ep-5f;
            func_00366BC8(first, (PackedWheelResponse *)firstRecordBytes, 0, secondStep,
                          firstGainPair[-1] / 2550.0f, firstGainPair[0] / 2550.0f);
            func_00366CD8(first, (PackedWheelResponse *)firstRecordBytes);
        }
        {
            func_005A48D8(second, 0, sizeof(*second));
            f32 firstStep = !firstRecordBytes[0xa0] ? 0x1.c9870ap-9f : 0x1.c71c6ep-4f;
            func_00366B28(second, (PackedWheelResponse *)secondRecordBytes, 0, firstStep, firstRecordBytes[0xbc] / 2550.0f);
            f32 secondStep = !firstRecordBytes[0xbf] ? 0x1.010100p-8f : 0x1.c71c6ep-5f;
            func_00366BC8(second, (PackedWheelResponse *)secondRecordBytes, 0, secondStep,
                          secondGainPair[-1] / 2550.0f, secondGainPair[0] / 2550.0f);
            func_00366CD8(second, (PackedWheelResponse *)secondRecordBytes);
        }
        {
            func_005A48D8(third, 0, sizeof(*third));
            f32 firstStep = !firstRecordBytes[0x140] ? 0x1.c9870ap-9f : 0x1.c71c6ep-4f;
            func_00366B28(third, thirdRecord, 0, firstStep, firstRecordBytes[0x15c] / 2550.0f);
            f32 secondStep = !firstRecordBytes[0x15f] ? 0x1.010100p-8f : 0x1.c71c6ep-5f;
            const WheelResponseTail *thirdTail = (const WheelResponseTail *)
                (bank + (thirdTailOffset - (int)(sizeof(PackedWheelResponse) * 8)));
            func_00366BC8(third, thirdRecord, 0, secondStep,
                          thirdTail->negativeAmplitude / 2550.0f, thirdRecord->tail.positiveAmplitude / 2550.0f);
            thirdTailOffset += sizeof(PackedWheelResponse);
            func_00366CD8(third, thirdRecord);
        }
        secondGainPair += sizeof(PackedWheelResponse);
        secondRecordBytes += sizeof(PackedWheelResponse);
        ++second;
        firstGainPair += sizeof(PackedWheelResponse);
        firstRecordBytes += sizeof(PackedWheelResponse);
        ++first;
        ++third;
        ++thirdRecord;
        if (--remaining < 0)
            break;
    }

    // Decode the remaining tuning parameters, then the special-contact speed curve.
    u8 *tail = (u8 *)&D_006224B0;
    func_0034F6A0((char *)tail);
    WheelSpeedResponse *out = &D_00844050;
    u8 *specialBytes = tail + sizeof(PackedWheelResponse) * 12;
    const PackedWheelSpeedResponse &special = *(const PackedWheelSpeedResponse *)specialBytes;
    f32 tenths = 0x1.999998p-4f;
    f32 speedUnit = 0x1.638e36p+1f;
    // The packed speeds are in tens of km/h; the consumer uses m/s (inferred).
    f32 scale = special.scale * tenths;
    f32 lowSpeed = special.lowSpeed * speedUnit;
    f32 highSpeed = special.highSpeed * speedUnit;
    f32 lowValue = special.lowValue * tenths;
    f32 highValue = special.highValue * tenths;
    out->highValue = highValue;
    out->scale = scale;
    out->highSpeed = highSpeed;
    out->lowSpeed = lowSpeed;
    out->lowValue = lowValue;
}
