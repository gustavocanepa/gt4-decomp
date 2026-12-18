/* compiler: ee-gcc2.96-no-strict-aliasing */
// Build the rows returned by MNetwork::getUniverseInformation. Script handles
// own counted references. A push returns another owning handle, which is
// destroyed at the end of the insertion expression.
struct HeapTag { const char *name; };
extern "C" HeapTag *typeInfo__Char();
extern "C" void adhoc__deallocateAligned(void *, int, int, const char *);
extern "C" unsigned func_0057F260(const char *) throw();

struct StringRep {
    int length, capacity, references, privateCopy;
    char *data() { return reinterpret_cast<char *>(this + 1); }
    char *acquire();
    void release() {
        if (--references == 0) {
            int size = capacity + sizeof(StringRep);
            adhoc__deallocateAligned(this, size, 4, typeInfo__Char()->name);
        }
    }
};
extern "C" char *func_005C2560(StringRep *);
extern StringRep D_00659FA8;

inline char *StringRep::acquire() {
    if (privateCopy)
        return func_005C2560(this);
    ++references;
    return data();
}

struct String {
    char *text;
    StringRep *rep() const { return reinterpret_cast<StringRep *>(text) - 1; }
    String &replace(unsigned, unsigned, const char *, unsigned) __asm__("func_005C2630");
    String(const char *s) {
        text = D_00659FA8.acquire();
        replace(0, static_cast<unsigned>(-1), s, func_0057F260(s));
    }
    String(const String &other) { text = other.rep()->acquire(); }
    ~String() { rep()->release(); }
};

struct Ref {
    void *object;
    Ref(const Ref &) __asm__("func_00309360");
    ~Ref() __asm__("func_00309378");
};
struct StringRef : Ref {
    StringRef(const String &) __asm__("func_00314B20");
    ~StringRef() __asm__("func_00312318");
};
struct IntRef : Ref {
    IntRef(int) __asm__("func_002FE278");
    ~IntRef() __asm__("func_002FC870");
};
struct ArrayObject {
    Ref push(const Ref &) __asm__("func_002EEEB0");
};
struct Array : Ref {
    Array() __asm__("func_002EFBF0");
    Array(const Array &) __asm__("func_002ED5A8");
    ~Array() __asm__("func_002ED5C0");
    ArrayObject *operator->() { return static_cast<ArrayObject *>(object); }
};

// The field meanings in this network record have not all been recovered.
// Each presence flag guards one or more fields in the exported script row.
struct UniverseEntry {
    char unknown[0x1c];
    // Bits may describe a group of columns. A missing column still has a
    // position in the result and receives the corresponding fallback below.
    unsigned flags;
    int number;
    char first[0x80];
    char second[0x80];
    int secondNumber;
    char third[0x100];
    int numbers[3];
    char fourth[8];
    char fifth[0x80];
    char sixth[0x80];
    char seventh[1];  // Only the start of the final field is needed here.
};

enum Presence {
    HasNumber = 0x4,
    HasFirstText = 0x8,
    HasSecondTextAndNumber = 0x10,
    HasThirdText = 0x20,
    HasNumberGroup = 0x40,
    HasFourthAndFifthText = 0x80,
    HasSixthText = 0x100,
    HasSeventhText = 0x200
};

struct EntryList {
    char unknown[0x5b30];
    int count;
};
struct Network {
    char unknown[0x5a8];
    EntryList *entries;
};
extern Network D_00645570;
extern const char D_00696C68[];
extern "C" const UniverseEntry *func_004F6CF0(Network *, int);

extern "C" Array func_001F1738(int /* contextHandle */)
{
    Array list;
    int count = D_00645570.entries->count;
    for (int i = 0; i < count; ++i) {
        const UniverseEntry *entry = func_004F6CF0(&D_00645570, i);
        Array row;
        row->push(IntRef(entry->flags & HasNumber ? entry->number : 9999));
        row->push(StringRef(String(entry->flags & HasFirstText ? entry->first : D_00696C68)));
        row->push(StringRef(String(entry->flags & HasSecondTextAndNumber ? entry->second : D_00696C68)));
        row->push(IntRef(entry->flags & HasSecondTextAndNumber ? entry->secondNumber : -1));
        row->push(StringRef(String(entry->flags & HasThirdText ? entry->third : D_00696C68)));
        row->push(IntRef(entry->flags & HasNumberGroup ? entry->numbers[0] : -1));
        row->push(IntRef(entry->flags & HasNumberGroup ? entry->numbers[1] : -1));
        row->push(IntRef(entry->flags & HasNumberGroup ? entry->numbers[2] : -1));
        row->push(StringRef(String(entry->flags & HasFourthAndFifthText ? entry->fourth : D_00696C68)));
        row->push(StringRef(String(entry->flags & HasFourthAndFifthText ? entry->fifth : D_00696C68)));
        row->push(StringRef(String(entry->flags & HasSixthText ? entry->sixth : D_00696C68)));
        row->push(StringRef(String(entry->flags & HasSeventhText ? entry->seventh : D_00696C68)));
        list->push(row);
    }
    return list;
}
