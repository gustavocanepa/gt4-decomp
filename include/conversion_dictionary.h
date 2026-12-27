#ifndef GT4_CONVERSION_DICTIONARY_H
#define GT4_CONVERSION_DICTIONARY_H

/* The writable dictionaries of the text conversion engine: the data behind func_004BC818 to func_004BE3B8. All names
 * are inferred.
 *
 * A dictionary id holds the kind in its high byte (0x200 or 0x300) and the entry in its low byte. A dictionary's data
 * starts with index rows of three big-endian 16-bit record numbers. Each of the three columns is sorted on its own
 * (for kind 0x200 both text columns use all of the text at p18):
 *   byte offset 4: by the last bytes of the text at p18 (func_004BDAE8 picks them), compared from the end, then p1c;
 *   byte offset 0: by a longer tail of the same text, compared from its start;
 *   byte offset 2: by h14.
 * The 20-byte packed records follow the index rows. */

#include "types.h"
#include "conversion_allocator.h"

/* One record, unpacked by func_004BC978 and packed by func_004BCC50. */
typedef struct DictionaryRecord {
    u16 index;                  /* 0x00 */
    u16 checksum;               /* 0x02: zero for an empty record */
    u8 bytes[6];                /* 0x04 */
    u16 hA;                     /* 0x0A */
    union {
        u32 w0C;                /* func_004BCE90 compares hC, len1 and len2 through this word */
        struct {
            u16 hC;             /* 0x0C */
            u8 len1;            /* 0x0E: length of the text at p18 */
            u8 len2;            /* 0x0F: length of the text at p1c */
        } s;
    } u;
    union {
        u32 word;
        u8 b[4];
    } tail;                     /* 0x10 */
    u16 h14;                    /* 0x14: place of the texts, see func_004C0508 */
    u16 pad16;
    u8 *p18;                    /* 0x18 */
    u8 *p1c;                    /* 0x1C */
} DictionaryRecord;

/* One dictionary. `data` is an address: func_004C48C8 points it 8 bytes into the caller's block and func_004C9BD0 into a
 * received file. Null when the entry is free. */
typedef struct DictionaryEntry {
    u8 *data;
    u32 size;                   /* 0x04: bytes at data */
    u16 used;                   /* 0x08: index rows in use */
    u16 a;                      /* 0x0A: room for a + b records; kind 0x200 has only a */
    u16 b;                      /* 0x0C */
    u8 flag;                    /* 0x0E */
    u8 padF;
} DictionaryEntry;

/* The object at ConversionContext::dictionary, 0xB4 bytes (func_004BBE90 clears that many).
 *
 * The entry index comes from the low byte of an id and is not checked where the arrays are used. The array sizes come
 * from other code: func_004BEC88 visits entries 0 to 5 of kind 0x300, func_004C48C8 fills entry 0, and func_004C9790
 * and func_004C99B8 accept 1 to 5. Kind 0x200 is inferred to have one entry, because the next array starts 16 bytes
 * later; no code that fills it has been found. */
typedef struct ConversionDictionary {
    char pad0[0x40];
    DictionaryEntry kind200[1]; /* 0x40 */
    DictionaryEntry kind300[6]; /* 0x50 */
    char padB0[4];
} ConversionDictionary;

typedef char DictionaryRecordSizeCheck[sizeof(DictionaryRecord) == 0x20 ? 1 : -1];
typedef char DictionaryEntrySizeCheck[sizeof(DictionaryEntry) == 0x10 ? 1 : -1];
typedef char ConversionDictionarySizeCheck[sizeof(ConversionDictionary) == 0xB4 ? 1 : -1];

#ifdef __cplusplus
#define DICTIONARY_NOTHROW throw()
extern "C" {
#else
#define DICTIONARY_NOTHROW
#endif

int func_004BC978(ConversionDictionary *dictionary, u16 id, DictionaryRecord *rec, int check) DICTIONARY_NOTHROW;
void func_004BCC50(ConversionContext *context, DictionaryRecord *rec, u16 id) DICTIONARY_NOTHROW;
s32 func_004BCE90(ConversionContext *context, DictionaryRecord *rec, u16 id, u16 *found) DICTIONARY_NOTHROW;
int func_004BDA70(ConversionContext *context, u16 id, int off, int flag) DICTIONARY_NOTHROW;
int func_004BDF68(ConversionContext *context, u16 id, DictionaryRecord *key) DICTIONARY_NOTHROW;

#ifdef __cplusplus
}
#endif

#endif
