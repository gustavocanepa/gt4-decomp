#ifndef GT4_STREAM_RECORD_H
#define GT4_STREAM_RECORD_H

/* One of the 512 outgoing/incoming byte streams that func_00515EE8 looks up. Shared by the
 * functions that send (func_005186A8), pack (func_00518418) and receive (func_0051A9D8) them.
 * All names are inferred. */

typedef struct ByteStream {
    int head, tail;
    unsigned int capacity;
    unsigned int used;          /* bytes waiting, returned by func_00538530 */
    char *data;
    char *target;               /* third argument of func_00537FC8 */
} ByteStream;

typedef struct StreamRecord {
    unsigned char state;        /* 2: open */
    unsigned char attribute1, buffered, type;
    unsigned char closing;      /* close once nothing is waiting */
    unsigned char viaHost;      /* send to the host instead of the owner */
    char pad6[2];
    unsigned int owner;         /* player to send to */
    unsigned int sender;        /* player whose data func_0051A9D8 stored */
    char *base, *end, *cursor;
    int word1C;
    int rate;                   /* bytes per second; func_0051A9D8 sets 90000 */
    char pad24[2];
    unsigned short chunk;       /* most bytes taken for one message */
    int stamp;                  /* network time of the last message */
    ByteStream stream;
} StreamRecord;

#endif
