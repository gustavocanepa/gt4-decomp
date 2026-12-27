#include "file_key.h"

/* Decodes the 7-character code stored at +0xD of a file name into its key. The by-value return of
 * the key is what gives the original its frame. */
extern "C" unsigned long long func_001CBDC8(const signed char *text, int count);

extern "C" FileKey func_001CBEB0(const char *name) {
    FileKey key;
    key.value = func_001CBDC8((const signed char *)name + 0xD, 7);
    return key;
}
