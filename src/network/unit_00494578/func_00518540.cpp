#include "sync_entry.h"
extern SyncSession *D_00854150;
extern "C" StreamRecord *func_00515EC8(unsigned int) throw();
extern "C" int func_00515F98(int *, SyncSession *) throw();
extern "C" int func_00532588(void *, int, int, int, const void *);
extern "C" void func_00518540(unsigned int arg0, unsigned int arg1) {
    struct { int id; unsigned char data; } sp;
    unsigned int v = arg0;
    if (arg1 < 0x1000) {
        SyncSession *g = D_00854150;
        if (g) {
            StreamRecord *r = func_00515EC8(arg1);
            if (r && func_00515F98(&sp.id, g) == 0 && (unsigned int)sp.id < 0x40) {
                if (D_0064B4B4->hostedStreams[r->type] && g->id != sp.id) {
                    v = (~v == 0) ? sp.id : v;
                }
                sp.data = arg1;
                func_00532588(g, v, 5, 1, &sp.data);
            }
        }
    }
}
