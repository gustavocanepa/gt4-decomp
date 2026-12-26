#include "text_editor.h"
#include "shim/stddef.h"
extern "C" short func_004B8520(TextEditor *s) {
    char *e = (char *)s + s->active * sizeof(TextEditorGroup);
    e = e + s->cursor * sizeof(TextEditorEntry);
    return *(short *)(e + offsetof(TextEditor, groups) + offsetof(TextEditorGroup, ents) + offsetof(TextEditorEntry, cursorValue));
}
