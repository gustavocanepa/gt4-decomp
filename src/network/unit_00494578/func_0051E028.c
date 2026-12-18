/* compiler: ee-gcc2.96-nsa-as2004 */

#include "types.h"

/* Partial layouts: field names describe observed use. */
struct MessageOwner {
    char pad00[8];
    u32 id;
};
struct MessageRequest {
    u32 id;
    char pad04[0xC];
    u64 address __attribute__((packed));
    u16 code;
    char pad1A[2];
    u16 sequence;
    char pad1E[0x58 - 0x1E];
    u16 extra;
    char pad5A[0x70 - 0x5A];
    char timer[8];
};
struct NetworkUtility {
    char pad00[0x7C];
    void (*format)(char *, u64);
};

extern struct NetworkUtility *D_0064B4B0;
extern char D_00863778[];
extern s32 network__return29(void);
extern void func_00520280(s8 *, s8 *, s8 *);
extern s32 func_00538F70(void *, u32);
extern s32 func_00539068(void *, u32);
extern s32 network__readWordAt0x0ViaGlobal0x64B47C(void);
extern s32 func_0051E158(struct MessageOwner *, u32, s32, const void *, u32, s32);
extern void func_0053A860(void *);

s32 func_0051E028(struct MessageRequest *arg, struct MessageOwner *owner) {
    u16 *sequence;
    char *cursor = D_00863778;
    u16 *extra;
    u16 *code;
    s32 result;
    s8 header[3];
    u32 *requestId;
    char *buffer = D_00863778;
    requestId = &arg->id;
    if (*requestId != owner->id) {
        return 2;
    }
    if (network__return29() != 0x1D) {
        return 0xCB20;
    }
    func_00520280(&header[0], &header[1], &header[2]);
    cursor[0] = header[0];
    cursor[1] = header[1];
    sequence = &arg->sequence;
    cursor[2] = header[2];
    cursor += 3;
    func_00538F70(cursor, *sequence);
    cursor += 2;
    func_00539068(cursor, network__readWordAt0x0ViaGlobal0x64B47C());
    cursor += 4;
    D_0064B4B0->format(cursor, arg->address);
    cursor += 16;
    code = &arg->code;
    func_00538F70(cursor, *code);
    extra = &arg->extra;
    func_00538F70(cursor + 2, *extra);
    result = func_0051E158(owner, 0x16, 0xFFFF, buffer, 0x1D, 1);
    if (result) {
        return result;
    }
    func_0053A860(arg->timer);
    return 0;
}
