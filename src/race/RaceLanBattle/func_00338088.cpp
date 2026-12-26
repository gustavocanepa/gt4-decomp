/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * func_00338088: per-frame network step of the LAN battle (RaceLanBattle), called by
 * RaceLanControlManager__virtual_06. Counterpart of func_00337A70, which unpacks what every player sent.
 *
 * Handles the messages waiting in the session's ack queue (message 1 ends the race), then sends this
 * player's input for the frame: driving input, pad state and the packed timing/state word. If the
 * session does not take it, it calls func_00337260, which shows a message and stops the race.
 *
 * Field and helper names are inferred.
 */
#include "types.h"
#include "ack_queue.h"

struct Session {
    char pad0[0x1FC];
    s32 closed;
    char pad200[0x8800 - 0x200];
    AckQueue acks;
    bool pending() { return !closed && acks.count != 0; }
};

struct Status { u16 unk0; u16 flags; };

struct Control {
    s32 *data;
    s32 buttons;
    char pad8[0x10];
    s32 x, z, y;
    s32 getButtons() const { return buttons; }
    s32 getX() const { return x; }
    s32 getY() const { return y; }
    s32 getZ() const { return z; }
};

/* One player's entry in the frame, without the frame number (Entry in func_00337A70). */
struct AutomobileControlPacket { char b[0x20]; };
struct RaceInputObject;
struct RaceInputRequest;
struct Packet {
    u32 flags;
    AutomobileControlPacket input;
    char clock[0xC];
    s32 buttons;
    u16 x, y;
    s32 z;
    u32 state;
};
typedef char PacketSizeCheck[sizeof(Packet) == 0x40 ? 1 : -1];

struct VEntry { s16 delta, index; void (*fn)(void *); };
struct Car { char data[0x214]; };

struct RaceLanBattle {
    char pad0[0x64];
    VEntry *vtable;
    char pad68[0xE444 - 0x68];
    s32 player;
    char padE448[0xE454 - 0xE448];
    s32 local;
    s32 active;
    char padE45C[0xE480 - 0xE45C];
    Session *session;
    char padE484[0xE50C - 0xE484];
    Car cars[5];
    char padEF70[0xF184 - 0xEF70];
    char input[0x14];
    char status[0xF2F4 - 0xF198];
    Control control;
    char padF318[0xF370 - 0xF318];
    u32 flags;

    /* Virtual slot 79 (RaceLanBattle__virtual_79). */
    void endRace() {
        VEntry *entry = &vtable[80];
        entry->fn((char *)this + entry->delta);
    }
};

extern "C" void *func_005A48D8(void *, s32, u32);
extern "C" void *func_0055F1F0(void *);
extern "C" s32 func_003378E0(void *, s32);
extern "C" void *func_00335E68(void *) throw();
extern "C" void RaceInput__getAutomobileControl(RaceInputObject *, AutomobileControlPacket *, RaceInputRequest *);
extern "C" f32 func_0033D928(s32 *, s32 *);
extern "C" char *func_004601A8(void);
extern "C" void func_001024A8(void *);
extern "C" s32 func_00501B20(char *, const void *);
extern "C" void func_00337260(void *) throw();

/* Time value in hundredths in the high half, then one flag, a 14-bit number and a low bit. */
static inline u32 packState() {
    s32 number, bit;
    f32 time = func_0033D928(&number, &bit);
    u32 on = func_004601A8() != 0;
    u32 state = (u32)(time * 100.0f) << 16 | (bit & 1);
    state |= (u32)number << 1 | on << 15;
    return state;
}

extern "C" void func_00338088(RaceLanBattle *self, s32 frame) {
    if (!self->active) return;
    while (self->session->pending()) {
        Ack ack(self->session->acks.take());
        if (ack.id == 1) self->endRace();
    }
    Packet packet;
    func_005A48D8(&packet, 0, sizeof(Packet));
    u32 low = ((Status *)func_0055F1F0(self->status))->flags & 3;
    Control *control = &self->control;
    if (!func_003378E0(self, frame)) {
        u32 flags = self->flags;
        if ((flags & 0x18) == 0x10 || (flags & 0x18) == 0x18) self->flags = flags & ~0x18;
        if (self->local) {
            low |= 4;
            RaceInput__getAutomobileControl((RaceInputObject *)self->input, &packet.input, (RaceInputRequest *)func_00335E68(&self->cars[self->player]));
        }
    }
    u32 state = packState();
    func_001024A8(packet.clock);
    packet.buttons = control->getButtons();
    packet.x = control->getX();
    packet.y = control->getY();
    packet.z = control->getZ();
    packet.state = state;
    packet.flags = low | self->flags;
    if (!func_00501B20((char *)self->session, &packet)) func_00337260(self);
}
