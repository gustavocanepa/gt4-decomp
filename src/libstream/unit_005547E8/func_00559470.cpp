/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Under the pool lock, sets a playback pool entry up from row `index` of a table: copies the two
   words that follow the row's 8-byte header, empties both voice slots, takes a fresh id from
   func_0055C588 and finishes with func_005593F8. */
typedef int s32;
extern char D_00655340[];
extern char SDDRV__VoiceSystem__master_[];
extern "C" void func_00576100(void *section);
extern "C" void func_00576140(void *section);
extern "C" s32 func_0055C588(void *);
struct VoiceSlot { s32 voice; s32 unknown04; s32 unknown08; s32 unknown0C[3]; };
struct PlaybackPoolEntry { VoiceSlot voices[2]; s32 unknown30; s32 unknown34; s32 unknown38; };
struct RowData { s32 first; s32 second; };
/* An 8-byte row header; the data read here starts right after it (over the next row). */
struct Row { s32 unknown00; s32 unknown04; RowData data[0]; };
struct Table { char unknown00[0x10]; Row rows[1]; };
extern "C" void func_005593F8(PlaybackPoolEntry *e, s32 flags);
extern "C" void func_00559470(PlaybackPoolEntry *e, Table *table, s32 index, s32 flags) {
    func_00576100(D_00655340);
    e->unknown34 = table->rows[index].data[0].first;
    e->unknown30 = table->rows[index].data[0].second;
    for (s32 i = 0; i < 2; i++) {
        e->voices[i].voice = 0;
        e->voices[i].unknown04 = e->voices[i].unknown08 = -1;
    }
    e->unknown38 = func_0055C588(SDDRV__VoiceSystem__master_);
    func_005593F8(e, flags);
    func_00576140(D_00655340);
}
