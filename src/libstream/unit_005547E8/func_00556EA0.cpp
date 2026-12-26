/* Restarts the exchange with the motion platform: marks its geometry as not set up, sends the
   command at D_0064D248, empties the reply buffer and sends the command at D_0064D218. */
#include "libstream/motion_platform.h"

extern char D_0064D218[];
extern char D_0064D248[];
extern char D_00655290[];
extern "C" void func_00567018(void *, s32, void *, s32, s32);
extern "C" void func_005A48D8(void *, s32, s32);

extern "C" void func_00556EA0(MotionPlatform *self) {
    u8 *line = self->line;
    char *ports = D_00655290;
    self->ready = 0;
    func_00567018(ports, self->id, D_0064D248, 0x3, 0x1);
    func_005A48D8(line, 0, 0x40);
    self->wp = line;
    func_00567018(ports, self->id, D_0064D218, 0x25, 0x1);
}
