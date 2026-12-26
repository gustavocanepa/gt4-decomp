#ifndef GT4_PLAYER_RANGE_H
#define GT4_PLAYER_RANGE_H

/* What one player may use, returned by func_0051B8A8 and allocated by func_0051B968: a range of
 * shared-data entry ids (SyncEntry) and a range of streams. func_0051BAE0 sends the five words
 * after the first and the name. */
typedef struct PlayerRange {
    int joinTime;               /* network time at which func_00518EE0 announced the player */
    int word4;                  /* an entry id, or 0x1000 */
    int entryStart, entryCount;
    unsigned int start, count;
    char name[12];
} PlayerRange;

typedef char PlayerRangeSizeCheck[sizeof(PlayerRange) == 0x24 ? 1 : -1];

#endif
