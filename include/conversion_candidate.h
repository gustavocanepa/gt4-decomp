#ifndef GT4_CONVERSION_CANDIDATE_H
#define GT4_CONVERSION_CANDIDATE_H

/* Data shared by the text conversion functions around 0x004C7B38: dictionary matches for the
 * start of a text are collected in runs, and the best ones become a list of scored candidates.
 * The layouts are the ones the functions read, write and copy; every name is inferred. */

/* Flags of an entry. An entry with none of these refers to a word record. */
#define ENTRY_GENERATED 0x100000 /* made by func_004C2758, not found in a dictionary */
#define ENTRY_INDEXED   0xC00000 /* made by func_004C2348 or func_004C2B10 */

#define CONVERSION_NO_MEMORY 0x80000306

struct ConversionContext {
    char pad0[0x24];
    void *dictionary;
};

struct WordRecord {
    unsigned char bytes[6];
};

struct Entry {
    unsigned flags;
    union {
        struct WordRecord *word;
        struct {
            unsigned char length;
            unsigned char kind;
            short rank;
        } generated;
        struct {
            unsigned short index;
            unsigned char length;
            unsigned char outputLength; /* as func_004C8718 uses it, 0x400000 only */
        } indexed;
    } u;
    short wordAdjustment;
    unsigned short indexedPosition; /* position code in the low 9 bits */
    short indexedAdjustment;
    short unknownE;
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
    union {
        struct Entry *entries;
        struct Prefix *prefix;
    } u;
    unsigned short count;
    struct Run *next;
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

/* Rank of an entry by its kind. */
#define ENTRY_RANK(e) \
    (((e)->flags & ENTRY_GENERATED) ? (e)->u.generated.rank \
     : (((e)->flags & ENTRY_INDEXED) ? 0 : ((e)->u.word->bytes[5] & 0x1F)))

/* What an entry adds to its rank to give its score. */
#define ENTRY_ADJUSTMENT(e) \
    (((e)->flags & ENTRY_GENERATED) ? 0 \
     : (((e)->flags & ENTRY_INDEXED) ? (e)->indexedAdjustment : (e)->wordAdjustment))

/* Position code of a word: the low 6 bits of byte 4 above the top 3 bits of byte 5. */
static inline short wordPosition(struct WordRecord *word)
{
    return ((word->bytes[4] & 0x3F) << 3) | (word->bytes[5] >> 5);
}

#ifdef __cplusplus
extern "C" {
#endif
int func_004C0D00(struct ConversionContext *context, unsigned short *text, unsigned *allowed, struct Run **runs);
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
void func_004C8B50(struct ConversionContext *context, struct Candidate *candidates);
void func_004C8BB0(struct ConversionContext *context, struct Run *runs);
#ifdef __cplusplus
}
#endif

#endif
