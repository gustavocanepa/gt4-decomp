#ifndef GT4_CONVERSION_CANDIDATE_H
#define GT4_CONVERSION_CANDIDATE_H

/* Data shared by the text conversion functions around 0x004C7B38: dictionary matches for the
 * start of a text are collected in runs, and the best ones become a list of scored candidates.
 * The layouts are the ones the functions read, write and copy; every name is inferred. */

/* Flags of an entry. An entry with none of these refers to a word record. */
#define ENTRY_GENERATED 0x100000 /* made by func_004C2758, not found in a dictionary */
#define ENTRY_INDEXED   0xC00000 /* made by func_004C2348 or func_004C2B10 */

#define CONVERSION_NO_MEMORY 0x80000306

#include "conversion_allocator.h"

struct WordRecord {
    unsigned char bytes[6];
};

struct IndexedPayload {
    unsigned short index;
    unsigned char length, outputLength;
    unsigned char firstLength, secondLength;
    unsigned short position;
};

struct WordPayload {
    struct WordRecord *word;
    short adjustment;
    unsigned char font, unknownB;
};

struct GeneratedPayload {
    unsigned char length;
    unsigned char kind;
    short rank;
};

struct Entry {
    unsigned flags;
    union {
        struct WordPayload word;
        struct GeneratedPayload generated;
        struct IndexedPayload indexed;
    } payload;
    short indexedAdjustment;
    union {
        short unknownE;
        struct {
            unsigned char state;
            unsigned char unknownF;
        } indexedState;
    };
};

/* A piece already read before the text, with the set of position codes allowed after it. */
struct Prefix {
    unsigned char length;
    unsigned allowed[10];
};

/* All matches of one length. func_004C1B28 fills the same run with entries (for func_004C0D30)
 * or with a prefix (for func_004C0D00). */
struct Run {
    unsigned char length;
    void *data; /* Entry array in mode 1; Prefix in mode 2. */
    unsigned short count;
    struct Run *next;
};

/* The 0x1C-byte result record copied out of a scored list node. The next pointer is not exported. */
struct CandidateRecord {
    struct Entry entry;
    unsigned char prefixLength;
    unsigned char length;
    short rank;
    short score;
    unsigned char firstLength;
    unsigned char secondLength;
    struct Entry *second;
};

/* A scored result: one entry, or two joined ones when `second` is set. */
struct Candidate {
    struct Entry entry;
    unsigned char prefixLength;
    unsigned char length; /* includes the prefix */
    short rank;
    short score;
    unsigned char firstLength;
    unsigned char secondLength;
    struct Entry *second;
    struct Candidate *next;
};

typedef char EntrySizeCheck[sizeof(struct Entry) == 0x10 ? 1 : -1];
typedef char PrefixSizeCheck[sizeof(struct Prefix) == 0x2C ? 1 : -1];
typedef char RunSizeCheck[sizeof(struct Run) == 0x10 ? 1 : -1];
typedef char CandidateRecordSizeCheck[sizeof(struct CandidateRecord) == 0x1C ? 1 : -1];
typedef char CandidateSizeCheck[sizeof(struct Candidate) == 0x20 ? 1 : -1];

/* Rank of an entry by its kind. */
#define ENTRY_RANK(e) \
    (((e)->flags & ENTRY_GENERATED) ? (e)->payload.generated.rank \
     : (((e)->flags & ENTRY_INDEXED) ? 0 : ((e)->payload.word.word->bytes[5] & 0x1F)))

/* What an entry adds to its rank to give its score. */
#define ENTRY_ADJUSTMENT(e) \
    (((e)->flags & ENTRY_GENERATED) ? 0 \
     : (((e)->flags & ENTRY_INDEXED) ? (e)->indexedAdjustment : (e)->payload.word.adjustment))

/* Position code of a word: the low 6 bits of byte 4 above the top 3 bits of byte 5. */
static inline short wordPosition(struct WordRecord *word)
{
    return ((word->bytes[4] & 0x3F) << 3) | (word->bytes[5] >> 5);
}

#ifdef __cplusplus
extern "C" {
#endif
int func_004C0D00(struct ConversionContext *context, unsigned short *text, unsigned *allowed, struct Run **runs);
int func_004C0D60(struct ConversionContext *context, unsigned short *text, unsigned *allowed, struct Run **runs);
int func_004C0D30(struct ConversionContext *context, unsigned short *text, unsigned *allowed, struct Run **runs);
int func_004C2758(int kind, int length, unsigned *allowed, struct Entry *entry);
int func_004C6F00(struct ConversionContext *context, unsigned short *text, unsigned *values, unsigned *initial,
                  struct Candidate **out, struct Entry *last);
int func_004C7140(struct ConversionContext *context, struct Candidate **head, struct Entry *entry,
                  struct Entry *second, unsigned char *partLengths, unsigned char length, short rank,
                  short score, struct Prefix *prefix, int prefixLength);
int func_004C7478(struct ConversionContext *context, struct Candidate **head, unsigned short *text,
                  unsigned *allowed, struct Run *run, struct Prefix *prefix, int prefixLength, struct Entry *last);
int func_004C7B38(struct ConversionContext *context, unsigned short *text, unsigned *initial,
                  struct Prefix *prefix, struct Candidate **head, struct Entry *last);
int func_004C5EC0(struct ConversionContext *context, unsigned short *text, unsigned *values, struct Candidate **out,
                  struct CandidateRecord *first);
int func_004C80E0(struct ConversionContext *context, struct Candidate **list, unsigned short *text,
                  struct Prefix *prefix, unsigned *allowed);
int func_004C81D8(struct ConversionContext *context, struct Candidate **list, int count, struct Entry *entries,
                  struct Prefix *prefix);
int func_004C8438(struct ConversionContext *context, struct Candidate **list, unsigned short *text,
                  struct Prefix *prefix);
void func_004C8B50(struct ConversionContext *context, struct Candidate *candidates);
void func_004C8BB0(struct ConversionContext *context, struct Run *runs);
#ifdef __cplusplus
}
#endif

#endif
