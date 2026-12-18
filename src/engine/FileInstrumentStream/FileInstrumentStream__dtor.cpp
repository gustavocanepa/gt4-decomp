#include "gt4/FileInstrumentStream.h"
extern "C" void network__destroyAndDeleteIfOwned_004AFCE8(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *FileInstrumentStream__vtable;

extern "C" void FileInstrumentStream__dtor(struct FileInstrumentStream *self, int deleteFlags) {
    self->unk20 = &FileInstrumentStream__vtable;
    network__destroyAndDeleteIfOwned_004AFCE8(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
