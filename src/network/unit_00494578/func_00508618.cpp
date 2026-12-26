#include "list_request.h"

/* Requests the list whose replies func_00508F90 collects (inferred); see func_00508488. */
extern int D_0064A260;  /* list state: 5 is complete */
struct Request;
extern void (*D_0064A300)(int, int, int, unsigned);
extern void (*D_0064A2F4)(int, int, int, Request *);
extern int D_0064A258;
extern "C" void func_00507A68(int, int, int, unsigned);
extern "C" void func_00506A98(int, int, int, Request *);
extern "C" int func_0050A338(int);
extern "C" int func_0050A958(void);
extern "C" int func_0050A968(void);
extern "C" int func_0050B460(int, int, int, ListRequest *);

extern "C" int func_00508618(int flags, ListOptions options, ListCallback callback, void *user) {
    ListRequest request;
    unsigned int elapsed;
    if (D_00853538 == 0 || func_0050A968() != 1) return -5;
    if (func_0050A958() == 0) return -6;
    if (D_0064A260 == 5) {
        func_0053B310(&D_00853548, &elapsed);
        if (elapsed >= 31) D_0064A260 = 3;
        else return -10;
    }
    flags &= 0x40;
    if (flags != 0) func_0050A338(0x100);
    D_0064A2E4 = callback;
    D_0064A2FC = func_005087D0;
    D_0064A300 = func_00507A68;
    D_0064A2F4 = func_00506A98;
    D_0064A258 = options.word2;
    if (options.restart != 0) D_0064A260 = 1;
    request.user = user;
    request.config = D_0064A200;
    request.configValue = D_0064A214;
    request.type = 6;
    request.unit = options.unit;
    request.flags = flags | 1;
    request.total = options.count * options.unit;
    return func_0050B460(1, 0xE0, sizeof(request), &request) == 0 ? 0 : -7;
}
