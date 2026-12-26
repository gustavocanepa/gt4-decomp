#ifndef GT4_LIST_REQUEST_H
#define GT4_LIST_REQUEST_H

/* Shared by the two functions that ask the network library for a list (func_00508488 and
 * func_00508618), the reply handler func_005087D0 and their caller. All names are inferred.
 *
 * Both lists use message 0xE0 and one reply handler, which goes by the reply's type: 2 and 4
 * belong to func_00508488 (read by func_00508840), 6 and 8 to func_00508618 (func_00508F90). */

typedef struct ListOptions {
    signed char restart;        /* nonzero: the list's state goes back to 1 */
    char pad1;
    short word2;
    unsigned short count, unit; /* sent as count * unit, and unit */
} ListOptions;

typedef struct RequestConfig {
    int words[5];
} RequestConfig;

typedef struct ListRequest {
    void *user;                 /* handed back to the callback */
    RequestConfig config;
    int configValue;
    int type;                   /* 2 or 6 */
    short total;
    unsigned short unit;
    int flags;
} ListRequest;

typedef struct ListResult {
    void *list;                 /* array of pointers to the list-specific entries */
    unsigned count, seq;
    int pad;
} ListResult;

typedef struct ListReply {
    short family;
    char user[4];
    char pad6[2];
    int error;
    short seq, index;
    int type, flags;
} ListReply;
typedef void (*ListCallback)(int error, struct ListResult *result, void *user);
typedef void (*ListReplyHandler)(int, int, int, struct ListReply *);

/* Time stamp set by func_0053A860; func_0053B310 gives the whole seconds since then. */
typedef struct TimeStamp {
    unsigned int seconds, microseconds;
} TimeStamp;

typedef char ListOptionsSizeCheck[sizeof(ListOptions) == 8 ? 1 : -1];
typedef char ListRequestSizeCheck[sizeof(ListRequest) == 0x28 ? 1 : -1];
typedef char ListResultSizeCheck[sizeof(ListResult) == 0x10 ? 1 : -1];
typedef char ListReplySizeCheck[sizeof(ListReply) == 0x18 ? 1 : -1];
typedef char TimeStampSizeCheck[sizeof(TimeStamp) == 8 ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif

extern int D_00853538;              /* nonzero once func_00506668 has set the library up */
extern TimeStamp D_00853540;        /* when the func_00508488 list was completed */
extern TimeStamp D_00853548;
extern RequestConfig D_0064A200;
extern int D_0064A214;
extern ListReplyHandler D_0064A2FC;
extern ListCallback D_0064A2E0;     /* for func_00508488 */
extern ListCallback D_0064A2E4;     /* for func_00508618 */

int func_0053A860(void *now);
int func_0053B310(TimeStamp *since, unsigned int *seconds);
void func_005087D0(int, int, int, struct ListReply *);
int func_00508488(int flags, ListOptions options, ListCallback callback, void *user);
int func_00508618(int flags, ListOptions options, ListCallback callback, void *user);

#ifdef __cplusplus
}
#endif

#endif
