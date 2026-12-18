/* compiler: ee-gcc2.96-nsa-nosib */
typedef struct {
    char pad0[0x10];
    char lock[0x98];
    char listA8[8];
} Manager_004AC6F8;

typedef struct {
    char pad0[0x3C];
    char node[0xC];
} Item_004AC6F8;

extern Manager_004AC6F8 D_0084B480;

void network__callWithNonzeroWordAt0x48(Item_004AC6F8 *item);
void acquireLock(void *lock);
void releaseLock(void *lock);
void func_0057CB00(void *list, void *node);

void func_004AC6F8(Item_004AC6F8 *item) {
    Manager_004AC6F8 *m;
    network__callWithNonzeroWordAt0x48(item);
    m = &D_0084B480;
    acquireLock(m->lock);
    func_0057CB00(m->listA8, item->node);
    releaseLock(m->lock);
}
