#include "list_request.h"

/* Requests the list whose replies func_00508840 collects (inferred). Returns -5 or -6 if the
 * library is not ready, -10 if the last list was completed less than 31 seconds ago, -7 if the
 * request could not be sent and 0 on success. func_00508618 does the same for the other list.
 * The place of `D_0064A244 = 1` among the assignments is inferred from the original's instruction
 * order; the other four are in the same relative order as in func_00508618. */
extern int D_0064A234;  /* list state: 5 is complete */
extern int D_0064A22C;
extern int D_0064A244;  /* reply state: 1 makes func_00508840 start a new list */
extern "C" int func_0050A958(void);
extern "C" int func_0050A968(void);
extern "C" int func_0050B460(int, int, int, ListRequest *);

extern "C" int func_00508488(int flags, ListOptions options, ListCallback callback, void *user) {
    ListRequest request;
    unsigned int elapsed;
    if (D_00853538 == 0 || func_0050A968() != 1) return -5;
    if (func_0050A958() == 0) return -6;
    if (D_0064A234 == 5) {
        func_0053B310(&D_00853540, &elapsed);
        if (elapsed >= 31) D_0064A234 = 3;
        else return -10;
    }
    D_0064A2E0 = callback;
    D_0064A2FC = func_005087D0;
    D_0064A244 = 1;
    D_0064A22C = options.word2;
    if (options.restart != 0) D_0064A234 = 1;
    request.user = user;
    request.config = D_0064A200;
    request.configValue = D_0064A214;
    request.type = 2;
    request.unit = options.unit;
    request.flags = flags;
    request.total = options.count * options.unit;
    return func_0050B460(1, 0xE0, sizeof(request), &request) == 0 ? 0 : -7;
}
