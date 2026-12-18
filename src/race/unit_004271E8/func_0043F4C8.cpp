#include "types.h"
struct Slot { s64 q[47]; };
struct Self { s64 pad; Slot slots[3]; s64 pad2[4]; s32 cur; };
extern "C" s32 database__readD_006235A8RowByteAt0x22(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x3A(Slot *);
extern "C" s32 database__readRowByteAt0x38(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x2_00446360(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x2_004463A0(Slot *);
extern "C" s32 func_004463E0(Slot *);
extern "C" s32 database__readRowByteAt0xE(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x2_00446460(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0xA(Slot *);
extern "C" s32 database__readRowByteAt0x2_004464E0(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x2_00446520(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x4_00446560(Slot *);
extern "C" s32 database__readRowByteAt0x6_004465A0(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x6_004465E0(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x6_00446620(Slot *);
extern "C" s32 database__readRowByteAt0x6_00446660(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x8_004466A0(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x8_004466E0(Slot *);
extern "C" s32 database__readRowByteAt0x2_00446720(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x2_00446760(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x2_004467A0(Slot *);
extern "C" s32 database__readRowByteAt0x6_004467E0(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x6_00446820(Slot *);
extern "C" s32 database__readD_006235A8RowByteAt0x4_00446860(Slot *);
extern "C" s32 database__readRowByteAt0x6_004468A0(Slot *);
extern "C" s32 func_004468E0(Slot *);
extern "C" s32 func_0044A1B8(s32);

extern "C" s32 func_0043F4C8(Self *self, s32 id) {
    s32 r = -1;
    switch (id) {
    case 1:
        r = database__readD_006235A8RowByteAt0x2_00446360(&self->slots[self->cur]);
        break;
    case 2:
        r = database__readD_006235A8RowByteAt0x2_004463A0(&self->slots[self->cur]);
        break;
    case 3:
        r = func_004463E0(&self->slots[self->cur]);
        break;
    case 4:
        r = database__readRowByteAt0x2_004464E0(&self->slots[self->cur]);
        break;
    case 5:
        r = database__readD_006235A8RowByteAt0x2_00446520(&self->slots[self->cur]);
        break;
    case 7:
        r = database__readD_006235A8RowByteAt0xA(&self->slots[self->cur]);
        break;
    case 8:
        r = database__readD_006235A8RowByteAt0x4_00446560(&self->slots[self->cur]);
        break;
    case 10:
        r = database__readRowByteAt0xE(&self->slots[self->cur]);
        break;
    case 11:
        r = database__readD_006235A8RowByteAt0x22(&self->slots[self->cur]);
        break;
    case 13:
        r = database__readD_006235A8RowByteAt0x8_004466A0(&self->slots[self->cur]);
        break;
    case 14:
        r = database__readD_006235A8RowByteAt0x8_004466E0(&self->slots[self->cur]);
        break;
    case 15:
        r = database__readRowByteAt0x6_004465A0(&self->slots[self->cur]);
        break;
    case 16:
        r = database__readD_006235A8RowByteAt0x6_004465E0(&self->slots[self->cur]);
        break;
    case 17:
        r = database__readD_006235A8RowByteAt0x6_00446620(&self->slots[self->cur]);
        break;
    case 18:
        r = database__readRowByteAt0x6_00446660(&self->slots[self->cur]);
        break;
    case 19:
        r = database__readRowByteAt0x6_004467E0(&self->slots[self->cur]);
        break;
    case 20:
        r = database__readD_006235A8RowByteAt0x6_00446820(&self->slots[self->cur]);
        break;
    case 21:
        r = database__readD_006235A8RowByteAt0x2_00446760(&self->slots[self->cur]);
        break;
    case 22:
        r = database__readRowByteAt0x2_00446720(&self->slots[self->cur]);
        break;
    case 23:
        r = database__readD_006235A8RowByteAt0x2_004467A0(&self->slots[self->cur]);
        break;
    case 24:
        r = database__readD_006235A8RowByteAt0x2_00446460(&self->slots[self->cur]);
        break;
    case 25:
        r = database__readD_006235A8RowByteAt0x3A(&self->slots[self->cur]);
        break;
    case 26:
        r = database__readRowByteAt0x38(&self->slots[self->cur]);
        break;
    case 27:
        r = database__readD_006235A8RowByteAt0x4_00446860(&self->slots[self->cur]);
        break;
    case 28:
        r = database__readRowByteAt0x6_004468A0(&self->slots[self->cur]);
        break;
    case 31:
        r = func_004468E0(&self->slots[self->cur]);
        break;
    }
    if (r < 0) {
        if (func_0044A1B8(id)) r = 0;
    }
    return r;
}
