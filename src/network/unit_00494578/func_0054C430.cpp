// Provisional memory-card layouts supported by the initialization, polling,
// directory enumeration and SDK result consumers. Names are descriptive.
struct CardSlot {
    char path[0x40];
    int directoryPosition;
    int listedEntries;
    int lastTransferResult; // Byte count, or the transfer failure sentinel.
    int port;
    int slot;
    int refreshInfo;
    int cardType;
    int freeClusters;
    int formatted;
    int infoChanged;
    int operationStatus;
};
struct PortState {
    int port;
    int slotCount;
    int nextSlot;
    CardSlot slots[4];
};
struct PollingState { int currentPort; PortState ports[2]; };
// The worker (00549D98) checks stopRequested after waking, then processes
// requests or polls a card. The grouping after the two sync objects is provisional.
struct WorkerState {
    int stopRequested;
    PollingState polling;
    char requestState[0xc4];
};
struct Manager {
    void *thread;
    char synchronization[0x60];
    WorkerState worker;
};
// Keep the views consistent with the independently observed ABI strides.
typedef char CardSlotSizeCheck[sizeof(CardSlot) == 0x6c ? 1 : -1];
typedef char PortStateSizeCheck[sizeof(PortState) == 0x1bc ? 1 : -1];
typedef char PollingStateSizeCheck[sizeof(PollingState) == 0x37c ? 1 : -1];
typedef char ManagerSizeCheck[sizeof(Manager) == 0x4a8 ? 1 : -1];

// Non-owning EE thread ABI records. Addresses are encoded as 32-bit words;
// creation consumes the stack record and copies the two callback words.
// Field names are descriptive; the original header is not available.
typedef unsigned int ThreadAddress;
struct Callback {
    ThreadAddress entryAddress;
    ThreadAddress argumentAddress;
    Callback(void (*fn)(void *), void *arg)
        : entryAddress(reinterpret_cast<ThreadAddress>(fn)),
          argumentAddress(reinterpret_cast<ThreadAddress>(arg)) {}
};
struct Stack {
    ThreadAddress baseAddress;
    int byteSize;
    Stack(void *p, int n)
        : baseAddress(reinterpret_cast<ThreadAddress>(p)), byteSize(n) {}
};
extern int D_0064C404;
extern Manager *D_0064C3E4;
extern volatile int D_0064C3EC, D_0064C3F0;
extern void *D_0064C3FC;
// Completion state shared by the asynchronous transfer wrappers and callback.
// Other sources address busy/result through D_0086DD84 and D_0086DD88.
struct AsyncRequestState {
    int index;
    int busy;
    int completionResult;
};
extern AsyncRequestState D_0086DD80[8];
extern char D_0086E600[];
extern "C" void func_005621C0();
extern "C" void *exception__structor_0(unsigned);
extern "C" void func_00549798(Manager *);
extern "C" void func_00549808(CardSlot *);
extern "C" void func_00549C40(PollingState *);
extern "C" void func_00549D98(void *);
extern "C" void func_0054A230(void *);
extern "C" int func_00578B50(unsigned, int);
extern "C" int func_00578610(int);
extern "C" void *func_00578968(const Callback &, const Stack &, int);
extern "C" void *func_00575098(const Callback &, int);
extern "C" void func_005788B8(void *);

// Initialize memory-card polling and start the request and notification threads.
extern "C" void func_0054C430() {
    if (D_0064C404 != 0) return;
    D_0064C404 = 1;
    if (D_0064C3E4 == 0) {
        func_005621C0();
        Manager *manager = (Manager *)exception__structor_0(sizeof(Manager));
        func_00549798(manager);
        D_0064C3E4 = manager;

        int index;
        PollingState &polling = manager->worker.polling;
        for (index = 0; index < 2; ++index) {
            PortState &state = polling.ports[index];
            state.port = index;
            state.slotCount = 0;
            for (int i = 0; i < 4; ++i) {
                CardSlot *entry = &state.slots[i];
                entry->slot = i;
                entry->port = index;
                func_00549808(entry);
            }
        }
        D_0064C3E4 = manager;
        // Eight polls cover both ports when all four slots per port are present.
        WorkerState &worker = manager->worker;
        for (index = 0; index < 8; ++index) func_00549C40(&worker.polling);

        manager->thread = func_00578968(
            Callback(func_00549D98, manager), Stack(D_0086E600, 0x1000),
            func_00578610(func_00578B50(3, 0)));
        func_005788B8(manager->thread);
        // Shutdown (0054C620) also reads back each shared flag after writing it.
        D_0064C3EC = 1;
        (void)D_0064C3EC;
        D_0064C3F0 = 1;
        (void)D_0064C3F0;
        void *thread = func_00575098(
            Callback(func_0054A230, 0), func_00578610(func_00578B50(3, 0)));
        D_0064C3FC = thread;
        func_005788B8(thread);
    }
    for (int i = 0; i < 8; ++i) {
        D_0086DD80[i].index = i;
        D_0086DD80[i].busy = 0;
        D_0086DD80[i].completionResult = 0;
    }
}
