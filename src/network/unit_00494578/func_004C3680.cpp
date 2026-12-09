/* compiler: ee-gcc2.96-nsa-nosib */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
/* Returns the recency score for a text record, or zero if it has no usage
 * history. The sorted history words pack a 20-bit record ID and the low 12 bits
 * of a 28-bit usage stamp; stampHigh supplies the remaining 16 bits.
 *
 * Layout evidence: 004C4218 initializes the record bank and its borrowed views
 * into dictionary/history buffers. 004C3480 reads the prefix index, records and
 * reading suffixes; 004C1788/004C3288 decode output text. 004C0D78 inserts usage
 * stamps, evicting the oldest entry via 004C3850 when count equals capacity.
 * 004C1118 and 004C14A0 maintain/recover an interrupted history update using
 * storage after the arrays. No allocation or mutation occurs in this lookup.
 *
 * These are descriptive names, not recovered original identifiers. The meaning
 * of the dictionary header word and the tags remains unproven. The 256-entry
 * view follows the byte index, not an allocation size (004C4218 admits one bank).
 * Signed 16-bit search bounds preserve the original arithmetic.
 */
struct RecordBank {
    u8 tag;                     /* 0x00: initialized to zero by 004C4218 */
    char padding01[3];
    u8 *prefixIndex;             /* 0x04: five-byte entries, 004C3480 */
    u8 *records;                 /* 0x08: six-byte records */
    u32 dictionaryHeaderWord4;   /* 0x0C: copied from dictionary header +4 */
    u16 formatTag;               /* 0x10: initialized to four */
    char padding12[2];
    u8 *readingSuffixes;         /* 0x14: compressed suffix data */
    u16 *outputText;             /* 0x18: decoded by 004C3288 */
    u32 *packedHistory;          /* 0x1C: record ID | (stamp low bits << 20) */
    u16 *stampHigh;              /* 0x20: stamp bits 12..27 */
    u16 *capacity;               /* 0x24: history buffer header +10 */
    u16 *count;                  /* 0x28: history buffer header +8 */
};
struct RecordBankTable { RecordBank entries[256]; };
/* Other context members are outside this lookup's view. 004C4A90 binds the
 * reference stamp to persistent storage; 004C37B0 uses it to compute the score. */
struct Context {
    char otherMembers00[0x0c];
    u32 *referenceStamp;
    char otherMembers10[0x14];
    RecordBankTable *banks;
};
extern "C" short func_004C37B0(Context *, u32);
/* Keep this accessor on the flat bank view: its inline boundary preserves the
 * original address-expression lifetime across the count test and search loop. */
static inline u32 *keysAt(RecordBank *banks, unsigned index) {
    return banks[index].packedHistory;
}

extern "C" short func_004C3680(Context *self, u8 index, u32 key) {
    RecordBankTable *banks = self->banks;
    short found = 0;
    u16 count = *banks->entries[index].count;
    short high = count - 1;
    if (count == 0) return 0;
    while (found < high) {
        short middle = (found + high) / 2;
        if ((keysAt(banks->entries, index)[middle] & 0xfffff) < key)
            found = (short)(middle + 1);
        else high = middle;
    }
    u32 packed = banks->entries[index].packedHistory[found];
    if ((packed & 0xfffff) == key) {
        u32 stamp = (packed >> 20) + (banks->entries[index].stampHigh[found] << 12);
        return func_004C37B0(self, stamp);
    }
    return 0;
}
