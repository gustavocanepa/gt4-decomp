/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Instructions identical to the original (177), but NOT accepted as a match and not part of the build:
 * vendor and product are filled and never read, and the reason is not established.
 *
 * What the original shows: for every ready LUN it copies the SCSI vendor (8 bytes) and product (16 bytes)
 * into two NUL-terminated stack strings, before it tests whether a drive was already found, and it goes on
 * doing so for the remaining LUNs after one was. No instruction reads the strings.
 * Evidence for a debug print that the release build leaves out: the IOP module PDI_USBSTORAGE, which
 * answers func_00554408, fills these two fields from a SCSI INQUIRY and prints both itself.
 * Against it: no EE format string or print macro survives, so none is written here.
 * Without the copies, 135 of 163 instructions differ, because the stack frame shrinks.
 *
 * USB mass storage: finds the first usable drive and mounts its FAT file system. The USB client
 * (func_00554350) is stored in self and refreshed; func_005543C0 returns its device table (a count, then
 * an (id, lun count) pair per device). The first ready LUN (status 0) whose probe (D_00660E80) opens is
 * kept in self->probe; otherwise the probe is dropped. With no drive, returns D_00694BF8. The partition
 * (func_004C9D30) and its boot sector (func_004C9F10) are then read; FAT16 (0x10) and FAT32 (0x20)
 * volumes get a new file system object (func_004CDD30 / func_004CE260) that replaces self->fs and 0 is
 * returned; any other type returns D_00694C08. */
typedef int s32;

extern "C" void *memcpy(void *, const void *, unsigned);

struct UsbLun {
    s32 status;
    char vendor[8];
    char product[16];
};
struct Partition {
    void *buf;
    s32 type;
};
struct BootSector {
    s32 a;
    s32 type;
    char pad[0x18];
};

struct UsbDevice;
struct Probe {
    virtual s32 open() = 0;
};
struct D_00660E80 : Probe {
    UsbDevice *dev;
    s32 id;
    s32 lun;
    s32 state;
    D_00660E80(UsbDevice *d, s32 i, s32 l) : dev(d), id(i), lun(l), state(0) {}
    s32 open();
};

struct FileSystemBase {
    char pad[0x78];
};
struct FileSystem : FileSystemBase {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual ~FileSystem();
};
struct FatFileSystem : FileSystem {
    s32 arg0;
    s32 arg1;
};

template <class T> struct Owner {
    T *p;
    T *get() const { return p; }
    void reset(T *q) { delete p; p = q; }
};

struct UsbStorage {
    UsbDevice *dev;
    Owner<D_00660E80> probe;
    Owner<FileSystem> fs;
};

extern char D_00694BF8[], D_00694C08[];
extern "C" UsbDevice *func_00554350(void);
extern "C" void func_005543A0(UsbDevice *);
extern "C" s32 *func_005543C0(UsbDevice *);
extern "C" UsbLun *func_00554408(UsbDevice *, s32, s32);
extern "C" void func_004C9D30(Partition *, D_00660E80 *);
extern "C" void *func_004C9E68(Partition *);
extern "C" void func_004C9E00(Partition *, s32);
extern "C" BootSector *func_004C9F10(BootSector *, D_00660E80 *, void *);
extern "C" void func_004CA210(BootSector *, s32);
extern "C" void func_004CDD30(FileSystem *, D_00660E80 *, void *, BootSector *);
extern "C" void func_004CE260(FileSystem *, D_00660E80 *, void *, BootSector *);

extern "C" char *func_001CB3A0(UsbStorage *self)
{
    self->dev = func_00554350();
    func_005543A0(self->dev);
    s32 *tbl = func_005543C0(self->dev);
    if (tbl[0] == 0) return D_00694BF8;
    s32 *q = tbl + 1;
    self->probe.reset(0);
    for (s32 j = 0; j < tbl[0]; j++) {
        s32 id = *q++;
        s32 n = *q++;
        for (s32 i = 0; i < n; i++) {
            UsbLun *lun = func_00554408(self->dev, id, i);
            if (lun->status != 0) continue;
            char vendor[9];
            char product[17];
            memcpy(vendor, lun->vendor, 8);
            vendor[8] = 0;
            memcpy(product, lun->product, 16);
            product[16] = 0;
            if (self->probe.get() != 0) continue;
            self->probe.reset(new D_00660E80(self->dev, id, i));
            if (self->probe.get()->open() != 0) continue;
            self->probe.reset(0);
        }
    }
    if (self->probe.get() == 0) return D_00694BF8;
    Partition part;
    func_004C9D30(&part, self->probe.get());
    void *src = func_004C9E68(&part);
    BootSector bs;
    func_004C9F10(&bs, self->probe.get(), src);
    switch (bs.type) {
    case 0x10: {
        FileSystem *fs = (FileSystem *)operator new(sizeof(FatFileSystem));
        func_004CDD30(fs, self->probe.get(), src, &bs);
        self->fs.reset(fs);
        break;
    }
    case 0x20: {
        FileSystem *fs = (FileSystem *)operator new(sizeof(FatFileSystem));
        func_004CE260(fs, self->probe.get(), src, &bs);
        self->fs.reset(fs);
        break;
    }
    default:
        func_004CA210(&bs, 2);
        func_004C9E00(&part, 2);
        return D_00694C08;
    }
    func_004CA210(&bs, 2);
    func_004C9E00(&part, 2);
    return 0;
}
