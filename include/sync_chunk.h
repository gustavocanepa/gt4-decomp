#ifndef GT4_SYNC_CHUNK_H
#define GT4_SYNC_CHUNK_H

#include "sync_session.h"

typedef struct SyncChunkPacket {
    unsigned char row, column;
    unsigned short size, count, index;
    unsigned char kind;
    char pad9[3];
    unsigned int length;
    int offset;
    char data[1];
} SyncChunkPacket;

typedef struct SyncChunkKey {
    SyncSession *owner;
    int id, kind;
    unsigned char row, column;
    char padE[2];
} SyncChunkKey;

typedef struct SyncChunkEntry {
    unsigned int state;
    unsigned int count, length;
    int total;
    SyncChunkKey key;
    int word20;
    unsigned char *flags;
    char *data;
} SyncChunkEntry;

#endif
