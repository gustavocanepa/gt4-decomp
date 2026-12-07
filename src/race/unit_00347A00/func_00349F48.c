#include "types.h"
struct Obj;
struct Input;
void func_00349418(struct Obj *, struct Input *);
void func_00343CF8(char *a, f32 b);
struct Self;
struct Packet;
void func_00349F48(struct Self *self, struct Packet *packet) {
    char *arg0 = (char *)self;
    struct Input *input = (struct Input *)packet;
    char *t;
    func_00349418((struct Obj *)arg0, input);
    t = arg0 + 0x104;
    *(f32 *)(t + 0x494) = *(f32 *)(t + 0x488);
    func_00343CF8(arg0, *(f32 *)(t + 0x48C));
}
