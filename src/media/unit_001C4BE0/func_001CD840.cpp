#include "file_key.h"

/* The key encoded in the file's name. */
extern "C" FileKey func_001CD840(void *file) {
    return func_001CBEB0((char *)file + 0x24);
}
