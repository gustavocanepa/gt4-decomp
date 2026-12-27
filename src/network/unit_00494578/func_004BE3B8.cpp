/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "track_records.h"

struct TableKind200 {
    char pad0[0x40];
    TrackEntry e[16];
};
struct TableOther {
    char pad0[0x50];
    TrackEntry e[16];
};
extern "C" void *func_004C3E98(u8 *, int, u32);

extern "C" int func_004BE3B8(TrackStore *fs, u16 id)
{
    int kind = id & 0xFF00;
    int cnt;
    u8 *ptr;
    u32 size;
    u16 cur;
    TrackRecord rec;

    if (kind == 0x200) {
        cnt = ((TableKind200 *)fs->tbl)->e[id & 0xFF].a;
    } else {
        TrackEntry *e = (TrackEntry *)((u32)fs->tbl + ((id & 0xFF) * 16 + 0x50));
        cnt = e->a + e->b;
    }
    cnt += 1;
    u32 total = cnt & 0xFFFF;
    if (kind == 0x200) {
        ptr = (u8 *)((TableKind200 *)fs->tbl)->e[id & 0xFF].p;
    } else {
        ptr = (u8 *)((TableOther *)fs->tbl)->e[id & 0xFF].p;
    }
    if (kind == 0x200) {
        size = ((TrackEntry *)(fs->tbl + (id & 0xFF) * 16 + 0x40))->a * 6 + 6;
    } else {
        TrackEntry *e = (TrackEntry *)((u32)fs->tbl + ((id & 0xFF) * 16 + 0x50));
        size = (e->a + e->b) * 6 + 6;
    }
    func_004C3E98(ptr, 0, size);
    cur = 1;
    while (cur < total) {
        int r;
        rec.index = cur;
        r = func_004BC978(fs->tbl, id, &rec, 0);
        if (r < 0) {
            return -1;
        }
        if (r != 0) {
            if (func_004BDF68(fs, id, &rec) < 0) {
                return -1;
            }
        }
        cur = cur + 1;
    }
    func_004BDA70(fs, id, 0, 0x100);
    func_004BDA70(fs, id, 4, 0x100);
    func_004BDA70(fs, id, 2, 0x100);
    return 0;
}
