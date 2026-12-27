#include "file_key.h"

extern "C" FileKey func_001CBEB0(const char *name);

/* The key encoded in the file's name. */
extern "C" FileKey func_001CD840(char *self) {
    return func_001CBEB0(self + 0x24);
}
