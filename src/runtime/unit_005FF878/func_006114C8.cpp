/* compiler: ee-gcc2.96-no-strict-aliasing */
struct EntryBase {
    char pad0[0x10];
    int priority;
    char pad14[0x60 - 0x14];
    int inUse;
    virtual void v1();
    virtual void v2();
    virtual void release(int);
};
struct Entry : EntryBase {
    char pad68[0x260 - 0x68];
} __attribute__((aligned(16)));
extern "C" {
extern char D_00655340[];
void func_00576100(char *lock);
void func_00576140(char *lock);
void func_0055A748(Entry *entry);
}
extern "C" Entry *func_006114C8(void *unused, Entry *first, int count, int priority)
{
 int i = 0;
 Entry *result = 0;
 func_00576100(D_00655340);
 Entry *start = first;
 for (i = 0; i < count; i++, first++) if (!first->inUse) { result = first; break; }
 if (!result) {
 i = 0; first = start;
 for (; i < count; i++, first++) if (first->priority < priority) { first->release(1); result = first; break; }
 }
 if (result) { func_0055A748(result); result->inUse = 1; }
 func_00576140(D_00655340);
 return result;
}
