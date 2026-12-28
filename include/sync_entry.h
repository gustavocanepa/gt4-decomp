#ifndef GT4_SYNC_ENTRY_H
#define GT4_SYNC_ENTRY_H

#include "stream_record.h"
#include "player_range.h"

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

#include "sync_session.h"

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

/* Function-table argument types. Names are inferred from actual consumers. */
typedef struct SyncStartResult { int kind; int status; } SyncStartResult;
typedef struct SyncCompletionEvent { int code; void *context; } SyncCompletionEvent;
typedef struct SyncHostEvent { SyncSession *session; int index; void *context; } SyncHostEvent;
/* 00537998 registers these in row 0; 0053A300 calls with session, receive context, peer and payload. */
typedef int (*SyncMessageHandler)(SyncSession *, int, int, void *);
typedef void (*SyncMessageUpdate)(SyncSession **, int *, int *);
typedef void (*SyncMessageObserver)(unsigned int, unsigned int, SyncSession *, int, int, void *);
typedef void (*SyncLayoutCallback)(int, int);
typedef void (*SyncLayoutChangeCallback)(int, int, int);
typedef void (*SyncStreamDataCallback)(int, unsigned int, const char *, unsigned int);
typedef int (*SyncStreamCloseCallback)(int, unsigned char);

typedef enum SyncMode { SYNC_MODE_0=0, SYNC_MODE_1=1, SYNC_MODE_2=2 } SyncMode;
typedef struct SyncStartConfig {
    int valid;
    SyncSession *session;
    char text[12];
    unsigned int entryCount, streamCount;
    SyncMode mode;
    void (*onComplete)(SyncCompletionEvent *);
    void *completionContext;
    void (*onPlayer)(SyncPlayerEvent *);
    void *playerContext;
    void (*onHost)(SyncHostEvent *);
    void *hostContext;
    int (*onHolder)(SyncHolderEvent *);
    void *holderContext;
    int (*acceptHolder)(SyncHolderRequest *);
    void *acceptContext;
} SyncStartConfig;

/* Layout registration inputs (004F95A8, 004F96C8). */
typedef struct SyncLayoutRow {
    int offset, stride, type, count;
} SyncLayoutRow;
typedef struct SyncLayoutDesc {
    const char *name;
    int size;
    SyncLayoutRow *rows;
    int count;
} SyncLayoutDesc;

/* State of the library, whose first 0xF4 bytes are the function table that func_00519080 fills. */
typedef struct SyncState {
    int (*f00)(int *,int); /* func_00518620 */
    int (*f04)(unsigned int,const char *,int); /* func_00517BF0 */
    void (*f08)(SyncSession *,int); /* func_00519468 */
    void (*f0C)(SyncSession *,unsigned int); /* func_00518E68 */
    int (*f10)(unsigned int); /* func_00517118 */
    int (*f14)(int *,int,int,unsigned int,int,int,int,int,int); /* func_00516F10 */
    int (*f18)(unsigned short *); /* func_00515E08 */
    int (*f1C)(SyncSession *); /* func_00518D28 */
    int (*f20)(unsigned int *,SyncStreamDataCallback,SyncStreamCloseCallback,void *); /* func_0051B7B8 */
    void (*f24)(SyncSession *,unsigned int); /* func_00518EE0 */
    SyncEntry * (*f28)(unsigned int); /* func_00515DD8 */
    int (*f2C)(SyncStartConfig *,SyncStartResult *); /* func_00516548 */
    int (*f30)(int *,SyncSession *); /* func_00515F98 */
    StreamRecord * (*f34)(unsigned int); /* func_00515EC8 */
    int (*f38)(int); /* func_00516130 */
    void (*f3C)(int,int,unsigned int); /* func_00516030 */
    int (*f40)(unsigned int); /* func_0051AF08 */
    int (*f44)(SyncSession *,int); /* func_00518B58 */
    PlayerRange * (*f48)(void *,unsigned int); /* func_0051B8A8 */
    void * (*f4C)(void); /* func_0051B858 */
    PlayerRange * (*f50)(void *,unsigned int); /* func_0051B968 */
    void (*f54)(void *,unsigned int); /* func_0051B9B8 */
    void (*f58)(void); /* func_0051BA60 */
    void (*f5C)(void *); /* func_0051B9F0 */
    void (*f60)(void); /* func_0051BAC0 */
    char pad64[4]; /* untouched by initialization */
    int (*f68)(void); /* func_0051B300 */
    int (*f6C)(int *,int,int,int,int,const SyncFieldOptions *); /* func_0051B310 */
    int (*f70)(unsigned int *,const char *,int); /* func_0051B568 */
    int (*f74)(unsigned int,SyncLayoutCallback,SyncLayoutChangeCallback,SyncLayoutCallback); /* func_0051B770 */
    int (*f78)(int *,SyncFilter); /* func_0051B720 */
    int (*createEntry)(int *,int,int,int,int,int,int,const void *,const char *,unsigned int); /* func_00516B40 */
    int (*f80)(int *,int,int,int,int,int,int,char *,const char *,unsigned int,unsigned int); /* func_00516950 */
    int (*f84)(int,unsigned int); /* func_005178D8 */
    int (*f88)(int); /* func_005193D0 */
    int (*f8C)(unsigned int); /* func_005162D0 */
    int (*f90)(int); /* func_00517180 */
    int (*f94)(int); /* func_005172D0 */
    void (*f98)(SyncSession *,int,int,int); /* func_00519BA0 */
    void (*f9C)(void); /* func_005189B0 */
    void (*fA0)(void); /* func_005186A8 */
    int (*fA4)(void); /* func_00518B70 */
    int (*fA8)(void); /* func_005164D0 */
    void (*fAC)(SyncSession *,unsigned int,int,int); /* func_0051B018 */
    SyncMessageHandler fB0; /* func_0051A280 */
    SyncMessageHandler fB4; /* func_00519E08 */
    SyncMessageHandler fB8; /* func_0051AC68 */
    SyncMessageHandler fBC; /* func_00537280 */
    SyncMessageHandler fC0; /* func_00519B78 */
    SyncMessageHandler fC4; /* func_0051A5D0 */
    SyncMessageHandler fC8; /* func_0051A820 */
    SyncMessageHandler fCC; /* func_0051A910 */
    SyncMessageHandler fD0; /* func_0051A9D8 */
    SyncMessageHandler fD4; /* func_0051ADA0 */
    SyncMessageHandler fD8; /* func_0051AE58 */
    char padDC[4]; /* untouched by initialization */
    int (*fE0)(int); /* func_00518990 */
    int (*fE4)(SyncSession *,int); /* func_0051BAE0 */
    int (*fE8)(int *,SyncSession *,unsigned int); /* func_0051B900 */
    SyncMessageHandler fEC; /* func_0051B1F0 */
    SyncMessageHandler fF0; /* func_0051B210 */
    unsigned int recordCount;
    unsigned int fieldCount;
    int filterCount;
    unsigned int streamTypeCount; /* stream channel bound in 00516F10 */
    int entryCount;             /* highest entry id in use + 1 */
    int status108;
    int word10C;                /* completion state, reset by player-range initialization/cleanup */
    StreamRecord *streams;      /* 512 records, allocated by 00515EE8 */
    unsigned int word114; /* network tick of the last peer refresh */
    SyncSession *session;
    SyncMode mode11C;
    void (*onComplete)(SyncCompletionEvent *event);
    void *completionContext;
    void (*onPlayer)(SyncPlayerEvent *event);
    void *playerContext;
    void (*onHost)(SyncHostEvent *);
    void *hostContext;
    SyncLayoutCallback onEntryCreated[16];
    SyncLayoutChangeCallback onEntryChanged[16];
    SyncLayoutCallback onEntryRemoved[16];
    SyncFilter filters[64];     /* by SyncEntry.filter, added by func_0051B720 */
    SyncField fields[1024];
    SyncRecord records[16];
    void (*onStreamData[16])(int, unsigned, const char *, unsigned);
    int (*onStreamClose[16])(int, unsigned char);
    void *hostedStreams[16]; /* opaque word; consumers test nonzero, never dereference */
    SyncEntry *entries[SYNC_ENTRY_COUNT];
    union {
        signed char states[SYNC_ENTRY_COUNT];
        unsigned int stateWords[SYNC_ENTRY_COUNT / 4]; /* first word cleared by 005328D0 */
    };
} SyncState;

typedef char SyncFieldChangeSizeCheck[sizeof(SyncFieldChange) == 0x18 ? 1 : -1];
typedef char SyncFieldOptionsSizeCheck[sizeof(SyncFieldOptions) == 0x10 ? 1 : -1];
typedef char SyncFieldSizeCheck[sizeof(SyncField) == 0x20 ? 1 : -1];
typedef char SyncRecordSizeCheck[sizeof(SyncRecord) == 0x228 ? 1 : -1];
typedef char SyncEntrySizeCheck[sizeof(SyncEntry) == 0x44 ? 1 : -1];
typedef char SyncHolderEventSizeCheck[sizeof(SyncHolderEvent) == 0x14 ? 1 : -1];
typedef char SyncHolderRequestSizeCheck[sizeof(SyncHolderRequest) == 0x10 ? 1 : -1];
typedef char SyncPlayerEventSizeCheck[sizeof(SyncPlayerEvent) == 0x10 ? 1 : -1];
typedef char SyncStateSizeCheck[sizeof(SyncState) == 0xF638 ? 1 : -1];

extern SyncState D_00854038;
extern SyncState *D_0064B4B4;   /* &D_00854038 once func_00519080 has run */

#endif
