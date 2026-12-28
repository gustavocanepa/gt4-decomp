/* Applies one received update packet: a 4-byte header (type, count, id) followed by `count` records of one index byte and
 * width*height bytes of data (inferred from the loop; the record size comes from the size table of the packet's type). Returns the number
 * of bytes consumed, or -1 for a malformed packet. When the entry for `id` is in state 2 the data is also copied into its two
 * destination buffers (at +0x1C and +0x20 of the entry; the entry is looked up by func_00515DD8) and the record is
 * time-stamped and reported through func_00516030. In any other state the packet is only walked to measure its length. Purpose of
 * the third argument unknown beyond being range checked against 64. */
#include "types.h"
#include "peer_message.h"
#include "sync_entry.h"
struct SyncUpdateHeader { u8 type, count; u16 id; };
extern "C" SyncEntry *func_00515DD8(u32) throw();
extern "C" void func_00516030(int, int, u32) throw();
extern "C" void *func_005A4724(void *, const void *, u32);
extern "C" int func_0051A280(SyncSession *unused0, int unused1, int peer, void *payload) {
    SyncUpdateHeader *header = (SyncUpdateHeader *)payload;
    u32 rangeCheckedArg = peer;
    if (rangeCheckedArg >= 64) return -1;
    if (header->id >= 4096) return -1;
    SyncState **contextSlot = &D_0064B4B4;
    SyncRecord *table;
    SyncField *recordSize;
    u32 recordIndex, i;
    int bytesConsumed = 4;
    u8 *cursor = (u8 *)(header + 1);
    if ((*contextSlot)->states[header->id] != SYNC_ENTRY_ACTIVE) {
        table = &(*contextSlot)->records[header->type];
        for (i = 0; i < header->count; i++) {
            recordIndex = *cursor++;
            if ((int)recordIndex >= table->count) return -1;
            recordSize = table->fields[recordIndex];
            bytesConsumed++;
            if (!recordSize) return -1;
            int dataBytes = recordSize->stride * recordSize->count;
            cursor += dataBytes;
            bytesConsumed += dataBytes;
        }
    } else {
        SyncEntry *entry = func_00515DD8(header->id);
        if (!entry) return -1;
        table = &(*contextSlot)->records[entry->layout];
        if (!table) return -1;
        for (i = 0; i < header->count; i++) {
            recordIndex = *cursor++;
            if ((int)recordIndex >= table->count) return -1;
            recordSize = table->fields[recordIndex];
            bytesConsumed++;
            if (!recordSize) return -1;
            int offset = table->offsets[recordIndex];
            char *secondCopy = entry->previous + offset;
            func_005A4724(entry->data + offset, cursor, recordSize->stride * recordSize->count);
            func_005A4724(secondCopy, cursor, recordSize->stride * recordSize->count);
            int dataBytes = recordSize->stride * recordSize->count;
            entry->fieldStamps[recordIndex] = D_0064B47C->time;
            cursor += dataBytes;
            bytesConsumed += dataBytes;
            func_00516030(entry->holder, header->id, recordIndex);
        }
    }
    return bytesConsumed;
}
