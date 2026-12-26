#ifndef GT4_TEXT_EDITOR_H
#define GT4_TEXT_EDITOR_H

/* Shared 32-bit text editor records. Names are inferred from the actual iterator
 * and group users, not from recovered original declarations. */
typedef struct TextEditorEntry {
    signed char type;
    char pad1;
    short cursorValue;             /* 004B8520 reads +2 */
    short start;
    short end;
} TextEditorEntry;

typedef struct TextEditorGroup {
    int x;                        /* group mode */
    char pad4[4];
    unsigned short *src;
    char *out;
    char pad10[0x214 - 0x10];
    int count;
    TextEditorEntry ents[64];
    int focus;                    /* 004B84F8 reads +0x418 */
} TextEditorGroup;

typedef struct TextEditor {
    char pad0[4];
    int n;
    char pad8[0x18];
    TextEditorGroup groups[2];
    int active;
    int cursor;
    int busy;
} TextEditor;

typedef char TextEditorEntrySizeCheck[sizeof(TextEditorEntry) == 8 ? 1 : -1];
typedef char TextEditorGroupSizeCheck[sizeof(TextEditorGroup) == 0x41C ? 1 : -1];
typedef char TextEditorSizeCheck[sizeof(TextEditor) == 0x864 ? 1 : -1];

#endif
