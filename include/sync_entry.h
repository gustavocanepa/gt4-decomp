#ifndef GT4_SYNC_ENTRY_H
#define GT4_SYNC_ENTRY_H

#include "stream_record.h"

/* Shared-data entries: named blocks of memory that the players of a network session keep in
 * step. An entry's bytes are described by one of 16 field layouts. All names are inferred. */

/* Passed to a field's own comparison. */
typedef struct SyncFieldChange {
    int id;                     /* of the entry */
    int field;                  /* index in the layout */
    int stride, count;
    char *data, *previous;
} SyncFieldChange;

/* When a field is sent. */
typedef struct SyncFieldOptions {
    unsigned int period;        /* least time between two sends */
    int mode;                   /* 0: only on request; 1: any change; 5: ask changed; else threshold */
    union {
        float threshold;        /* least difference that counts as a change */
        int (*changed)(SyncFieldChange *change);
    } condition;
    unsigned char flags;        /* send flags of the message */
    char pad0D[3];
} SyncFieldOptions;

/* One value of a layout, or an array of values. func_0051B310 fills these. */
typedef struct SyncField {
    int offset;                 /* in the entry's data */
    int stride, count;
    int type;                   /* below 16: value type; from 16: layout type - 16 (func_0051B448) */
    SyncFieldOptions options;
} SyncField;

/* A field layout; func_0051B568 fills it. */
typedef struct SyncRecord {
    int size;                   /* bytes of one entry's data */
    int count;                  /* fields in use */
    char name[0x20];
    SyncField *fields[64];
    int offsets[64];            /* offset of each field in the entry's data */
} SyncRecord;

typedef struct SyncEntry {
    unsigned char layout;
    unsigned char filter;       /* if set, a SyncState callback chooses the receivers */
    unsigned char attr2;        /* 3, 4: passed on when its owner leaves (func_00519468) */
    unsigned char attr3;
    int holder;                 /* player that may write it, -1 for none */
    int owner;                  /* player whose id range the entry is in */
    char name[16];
    char *data;
    char *previous;             /* data as last sent or received */
    int maskHigh, maskLow;      /* fields to send even if unchanged */
    int time2C;                 /* network time plus the creator's delay; use not established */
    int interval;               /* time between two full sends, 0 for none */
    unsigned int stamp;         /* time of the last full send or receive */
    unsigned int *peerStamps;   /* per player: time of the last full send to it */
    unsigned int *fieldStamps;  /* per field: time of the last send or receive */
    int word40;
} SyncEntry;

struct SyncSession;

/* Passed to the session's callback when an entry's holder changes, and (without type) to the one
 * that is asked first. */
typedef struct SyncHolderEvent {
    struct SyncSession *session;
    int holder;                 /* player, -1 for none */
    int id;                     /* of the entry */
    int type;                   /* answer to a request (1: granted), or 4: released */
    void *context;
} SyncHolderEvent;
typedef struct SyncHolderRequest {
    struct SyncSession *session;
    int holder;
    int id;
    void *context;
} SyncHolderRequest;

/* The part of the network session the shared-data functions use; its full size is not known. */
typedef struct SyncSession {
    char pad0[0x104];
    int id;                     /* local player, 0x100 for none */
    int hostId;
    char pad10C[0x150 - 0x10C];
    int peerCount;
    char pad154[0x168 - 0x154];
    int (*onHolder)(SyncHolderEvent *event);
    void *holderContext;
    int (*acceptHolder)(SyncHolderRequest *request); /* returns 1 to agree */
    void *acceptContext;
} SyncSession;

enum { SYNC_ENTRY_COUNT = 0x1000 };
/* SyncState.states: 0 outside every player's range, 1 free, 2 in use. */
enum { SYNC_ENTRY_ACTIVE = 2 };

/* Passed to the callback at SyncState.onPlayer. */
typedef struct SyncPlayerEvent {
    int type;                   /* 0: joined (func_00518EE0), 1: left (func_00519468) */
    SyncSession *session;
    int player;
    void *context;
} SyncPlayerEvent;

/* Chooses whether a player receives an entry. */
typedef int (*SyncFilter)(int player, unsigned int id);

/* State of the library, whose first 0xF4 bytes are the function table that func_00519080 fills. */
typedef struct SyncState {
    char pad0[0x7C];
    /* func_00516B40 */
    int (*createEntry)(int *out, int mode, int attr2, int delay, int filter, int interval, int attr3,
                       const void *data, const char *name, unsigned int layout);
    char pad80[0xF4 - 0x80];
    unsigned int recordCount;
    unsigned int fieldCount;
    int filterCount;
    unsigned int streamTypeCount; /* stream channel bound in 00516F10 */
    int entryCount;             /* highest entry id in use + 1 */
    char pad108[4];
    int word10C;               /* reset by player-range initialization/cleanup */
    StreamRecord *streams;      /* 512 records, allocated by 00515EE8 */
    char pad114[4];
    SyncSession *session;
    char pad11C[0x128 - 0x11C];
    void (*onPlayer)(SyncPlayerEvent *event);
    void *playerContext;
    char pad130[0x1F8 - 0x130];
    SyncFilter filters[64];     /* by SyncEntry.filter, added by func_0051B720 */
    SyncField fields[1024];
    SyncRecord records[16];
    void (*onStreamData[16])(int, unsigned, const char *, unsigned);
    int (*onStreamClose[16])(int, unsigned char);
    int hostedStreams[16];
    SyncEntry *entries[SYNC_ENTRY_COUNT];
    signed char states[SYNC_ENTRY_COUNT];
} SyncState;

typedef char SyncFieldChangeSizeCheck[sizeof(SyncFieldChange) == 0x18 ? 1 : -1];
typedef char SyncFieldOptionsSizeCheck[sizeof(SyncFieldOptions) == 0x10 ? 1 : -1];
typedef char SyncFieldSizeCheck[sizeof(SyncField) == 0x20 ? 1 : -1];
typedef char SyncRecordSizeCheck[sizeof(SyncRecord) == 0x228 ? 1 : -1];
typedef char SyncEntrySizeCheck[sizeof(SyncEntry) == 0x44 ? 1 : -1];
typedef char SyncHolderEventSizeCheck[sizeof(SyncHolderEvent) == 0x14 ? 1 : -1];
typedef char SyncHolderRequestSizeCheck[sizeof(SyncHolderRequest) == 0x10 ? 1 : -1];
typedef char SyncPlayerEventSizeCheck[sizeof(SyncPlayerEvent) == 0x10 ? 1 : -1];
typedef char SyncSessionSizeCheck[sizeof(SyncSession) == 0x178 ? 1 : -1];
typedef char SyncStateSizeCheck[sizeof(SyncState) == 0xF638 ? 1 : -1];

extern SyncState D_00854038;
extern SyncState *D_0064B4B4;   /* &D_00854038 once func_00519080 has run */

#endif
