#include "types.h"

struct Node {
    Node *next;
    char pad[4];
};

struct Obj {
    char pad0[0x98];
    Node *list;
};

extern "C" void func_00574EE8(void *arg0);
extern "C" void acquireLock(s32 a0);
extern "C" void releaseLock(s32 a0);

extern "C" void func_00502FA8(Obj *self)
{
    s32 sp[4];
    Node *n;
    Node *next;

    sp[0] = (s32)((char *)self + 0x68);
    acquireLock(sp[0]);
    n = self->list;
    self->list = 0;
    while (n != 0) {
        next = n->next;
        func_00574EE8((char *)n + 4);
        n = next;
    }
    releaseLock(sp[0]);
}
