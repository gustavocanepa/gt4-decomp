#ifndef TRACK_RECORDS_H
#define TRACK_RECORDS_H

/* Records of the track tables behind func_004BC818 to func_004BE3B8. All names are inferred.
 *
 * A track id holds the table kind in its high byte (0x200 or another) and the row in its low byte. A track's data
 * starts with index rows of three big-endian 16-bit record numbers. Each of the three columns is sorted on its own
 * (for kind 0x200 both text columns use all of the text at p18):
 *   byte offset 4: by the last bytes of the text at p18 (func_004BDAE8 picks them), compared from the end, then p1c;
 *   byte offset 0: by a longer tail of the same text, compared from its start;
 *   byte offset 2: by h14.
 * The 20-byte packed records follow the index rows. */

#include "types.h"

/* One record, unpacked by func_004BC978 and packed by func_004BCC50. */
typedef struct TrackRecord {
    u16 index;                  /* 0x00 */
    u16 checksum;               /* 0x02: zero for an empty record */
    u8 bytes[6];                /* 0x04 */
    u16 hA;                     /* 0x0A */
    union {
        u32 w0C;                /* func_004BCE90 compares hC, len1 and len2 through this word */
        struct {
            u16 hC;             /* 0x0C */
            u8 len1;            /* 0x0E: length of the text at p18 */
            u8 len2;            /* 0x0F: length of the text at p1c */
        } s;
    } u;
    union {
        u32 word;
        u8 b[4];
    } tail;                     /* 0x10 */
    u16 h14;                    /* 0x14: place of the texts, see func_004C0508 */
    u16 pad16;
    u8 *p18;                    /* 0x18 */
    u8 *p1c;                    /* 0x1C */
} TrackRecord;

/* One track of a table. */
typedef struct TrackEntry {
    u32 p;                      /* 0x00: address of the track's data */
    u32 size;                   /* 0x04 */
    u16 used;                   /* 0x08: index rows in use */
    u16 a;                      /* 0x0A: a + b records; kind 0x200 has only a */
    u16 b;                      /* 0x0C */
    char padE[2];
} TrackEntry;

typedef struct TrackStore {
    char pad0[0x24];
    char *tbl;                  /* 0x24: entries at +0x40 for kind 0x200, at +0x50 for the others */
} TrackStore;

typedef char TrackRecordSizeCheck[sizeof(TrackRecord) == 0x20 ? 1 : -1];
typedef char TrackEntrySizeCheck[sizeof(TrackEntry) == 0x10 ? 1 : -1];
typedef char TrackStoreSizeCheck[sizeof(TrackStore) == 0x28 ? 1 : -1];

#ifdef __cplusplus
#define TRACK_NOTHROW throw()
extern "C" {
#else
#define TRACK_NOTHROW
#endif

int func_004BC978(char *tbl, u16 id, TrackRecord *rec, int check) TRACK_NOTHROW;
void func_004BCC50(TrackStore *store, TrackRecord *rec, u16 id) TRACK_NOTHROW;
s32 func_004BCE90(TrackStore *store, TrackRecord *rec, u16 id, u16 *found) TRACK_NOTHROW;
int func_004BDA70(TrackStore *store, u16 id, int off, int flag) TRACK_NOTHROW;
int func_004BDF68(TrackStore *store, u16 id, TrackRecord *key) TRACK_NOTHROW;

#ifdef __cplusplus
}
#endif

#endif
