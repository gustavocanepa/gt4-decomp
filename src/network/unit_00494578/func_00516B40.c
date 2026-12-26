#include "peer_message.h"
#include "player_range.h"
#include "sync_entry.h"

PlayerRange *func_0051B8A8(void *session, unsigned int player);
char *func_005316F8(unsigned int size);
void func_00531738(void *);
void *func_005A48D8(void *dst, int value, unsigned int size);
void *func_005A4724(void *dst, const void *src, unsigned int size);
char *func_005A6AB0(char *dst, const char *src, unsigned int size);

/* Creates a shared-data entry in the first free id of the local player's range and stores the id
 * in *out. The entry gets a zero time stamp per player and per field, a copy of the name and, if
 * src is given, its data. In mode 2 nobody holds the new entry; otherwise the local player does.
 * If a buffer cannot be allocated everything is released and the id's old state is restored.
 * Returns 0, 0x13 (empty range or no free id), 0x15 (no local player or range), 0x16 (out of
 * memory) or 0x17 (bad arguments or no session). Names are inferred. */
int func_00516B40(int *out, int mode, int attr2, int delay, int filter, int interval, int attr3,
                  const void *src, const char *name, unsigned int layout) {
    SyncEntry *entry = 0; /* The original stores this zero; every path overwrites it before reading. */
    SyncSession *session;
    PlayerRange *range;
    SyncRecord *rec;
    int i, id, size, entryCount, count;
    signed char state;

    if (out == 0) return 0x17;
    *out = -1;
    if (name == 0) return 0x17;
    if (layout >= 16) return 0x17;
    session = D_00854038.session;
    if (session == 0) return 0x17;
    if (session->id == 0x100) return 0x15;
    range = func_0051B8A8(session, session->id);
    if (range == 0) return 0x15;
    count = range->entryCount;
    if (count <= 0) return 0x13;
    rec = &D_00854038.records[layout];
    for (i = 0; i < count; i++) {
        id = i + range->entryStart;
        if ((unsigned int)id < SYNC_ENTRY_COUNT) {
            state = D_00854038.states[id];
            if (state == SYNC_ENTRY_ACTIVE) continue;
            entryCount = D_00854038.entryCount;
            size = D_00854038.records[layout].size;
            entry = (SyncEntry *)func_005316F8(sizeof(SyncEntry));
            if (entry == 0) return 0x16;
            D_00854038.entries[id] = entry;
            D_00854038.states[id] = SYNC_ENTRY_ACTIVE;
            if (D_00854038.entryCount < id + 1) D_00854038.entryCount = id + 1;
            if (mode == 2) entry->holder = -1;
            else entry->holder = session->id;
            entry->owner = session->id;
            entry->attr2 = attr2;
            entry->attr3 = attr3;
            entry->filter = filter;
            entry->time2C = D_0064B47C->time + delay;
            entry->data = func_005316F8(size);
            entry->previous = func_005316F8(size);
            entry->peerStamps = (unsigned int *)func_005316F8(session->peerCount * 4);
            entry->fieldStamps = (unsigned int *)func_005316F8(rec->count * 4);
            if (!entry->data || !entry->previous || !entry->peerStamps || !entry->fieldStamps) {
                func_00531738(&entry->data);
                func_00531738(&entry->previous);
                func_00531738(&entry->peerStamps);
                func_00531738(&entry->fieldStamps);
                func_00531738(&entry);
                D_00854038.entryCount = entryCount;
                D_00854038.entries[id] = 0;
                D_00854038.states[id] = state;
                return 0x16;
            }
            func_005A48D8(entry->peerStamps, 0, session->peerCount * 4);
            func_005A48D8(entry->fieldStamps, 0, rec->count * 4);
            func_005A6AB0(entry->name, name, sizeof(entry->name) - 1);
            entry->name[sizeof(entry->name) - 1] = 0;
            entry->layout = layout;
            entry->stamp = 0;
            entry->interval = interval;
            if (src != 0) func_005A4724(entry->data, src, size);
            *out = id;
            return 0;
        }
    }
    return 0x13;
}
