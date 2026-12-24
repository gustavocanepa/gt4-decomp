/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Reads the rectangle last published on the channel registered under `key`.
 * The channel index comes from the object's map (func_005657E0); the channel's
 * ring buffer is drained into a 32-byte record (func_00554DD8 until it returns
 * 0, so the newest record wins). Bytes 0..5 hold x, y and w as little-endian
 * 16-bit values; every non-zero byte i from 6 up to the channel's record length
 * ORs (i - 6) * 2 into h. Returns an all-zero rectangle when the object is
 * inactive or the key is not registered.
 */
#include "types.h"

extern "C" void *memset(void *, int, unsigned int);

struct Ring;

struct Channel {
    s32 id;
    s32 length;
    u8 pad8[0x24 - 0x8];
};

struct Stream {
    char pad0[0x8];
    Ring *rings[2];
    char pad10[0x14 - 0x10];
    s32 active;
    char pad18[0x60 - 0x18];
    void *map;
    char pad64[0x6C - 0x64];
    Channel channels[2];
};

struct Rect16 {
    s16 x, y, w, h;
};

extern "C" s32 func_005657E0(void *map, s32 key, s32 *index);
extern "C" s32 func_00554DD8(Ring *ring, u8 *buffer, s32 capacity);

extern "C" Rect16 func_00565EF8(Stream *self, s32 key) {
    u8 record[32];
    Rect16 rect;
    s32 index;

    memset(&rect, 0, sizeof(rect));
    if (self->active == 0 || func_005657E0(self->map, key, &index) != 0)
        return rect;

    Channel &channel = self->channels[index];
    while (func_00554DD8(self->rings[index], record, channel.length) != 0)
        ;

    rect.x = record[0] | (record[1] << 8);
    rect.y = record[2] | (record[3] << 8);
    rect.w = record[4] | (record[5] << 8);
    for (s32 i = 6; i < channel.length; i++) {
        if (record[i] != 0)
            rect.h |= (i - 6) * 2;
    }
    return rect;
}
