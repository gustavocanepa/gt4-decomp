#ifndef GT4_DISC_RECORD_H
#define GT4_DISC_RECORD_H

/* ISO 9660 records of the game disc, as read by the volume scan (func_00548E20) and the path
 * lookup (func_00549130). Numeric fields are stored twice, little-endian first, and can start on
 * any byte. Only the fields the game uses are named. */

struct LittleEndian32 {
    unsigned char bytes[4];
};

/* Directory record; the name follows and sets the record's real length. */
struct DirectoryRecord {
    unsigned char length, extendedAttributeLength;
    LittleEndian32 extent;              /* first sector, relative to the volume */
    unsigned char extentBE[4];
    LittleEndian32 dataLength;          /* in bytes */
    unsigned char dataLengthBE[4];
    unsigned char pad12[7];
    unsigned char flags;                /* 2: directory */
    unsigned char pad1A[6];
    unsigned char nameLength;
    char name[1];
};

/* Start of a volume descriptor sector. */
struct VolumeDescriptor {
    unsigned char type;
    char id[5];                         /* "CD001" */
    char pad06[0x4A];
    LittleEndian32 volumeSpaceSize;     /* in sectors */
    unsigned char volumeSpaceSizeBE[4];
    char pad58[0x44];
    DirectoryRecord root;
};

typedef char DirectoryRecordSizeCheck[sizeof(DirectoryRecord) == 0x22 ? 1 : -1];
typedef char VolumeDescriptorSizeCheck[sizeof(VolumeDescriptor) == 0xBE ? 1 : -1];

/* Reads the little-endian half of a field into a register. Either load can touch any of the four
 * bytes, depending on the address, so both name the whole field. `record` is evaluated twice. */
#define READ_LE32(value, record, field) { \
    const LittleEndian32 *p = &(record).field; \
    asm volatile("lwl %0, 3+%1" : "=r"(value) : "m"((record).field)); \
    asm volatile("lwr %0, %1" : "=r"(value) : "m"(*p), "0"(value)); \
}

#endif
