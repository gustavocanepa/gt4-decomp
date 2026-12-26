#include "text_editor.h"
#include "shim/stddef.h"
int func_004B84F8(TextEditor *s) {
    char *e = (char *)s + s->active * sizeof(TextEditorGroup);
    return *(int *)(e + offsetof(TextEditor, groups) + offsetof(TextEditorGroup, focus));
}
