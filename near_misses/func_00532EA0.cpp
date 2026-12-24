/* Opens a transport connection for a node: fills a request with the caller's
   parameters, the global timeout and the node's event callbacks, then asks the
   transport layer to open it into node->handle. Returns 0 if the node is already
   open or the open succeeds; on failure closes the handle and returns 0x25. */
struct Event { int x0, x4, x8, xc; void *user; };
typedef void (*EventCb)(struct Event *);
typedef int (*DataCb)(void *, int);
enum NodeKind { NODE_KIND_NONE };
struct Node {
    char p0[0x100]; enum NodeKind kind; int x104; char p108[0x1c];
    EventCb cb; void *user; EventCb cb2; void *user2; DataCb rx; void *rx_user; DataCb tx; void *tx_user; int state, x148, x14c, x150, x154, x158, x15c, x160;
    void *handle;
};
enum Delivery { DELIVERY_DEFAULT, DELIVERY_UNRELIABLE, DELIVERY_RELIABLE };
struct Request {
    int port, addr, timeout, mode, size, reliable, limit;
    void (*onError)(int, Node *);
    void (*onClose)(unsigned short, Node *);
    void (*onRecv)(int, unsigned, Node *);
    void (*onSent)(int, int, int, void *);
    void (*onState)(int, Node *);
    Node *user;
};
struct Transport {
    int (*open)(Request *, void **);
    void (*close)(void *);
};
extern Transport *D_0064B4B8;
extern int D_0064B4F8;
extern "C" void func_005366B8(int, Node *);
extern "C" void func_00536758(unsigned short, Node *);
extern "C" void func_005368F8(int, unsigned, Node *);
extern "C" void func_00536A78(int, int, int, void *);
extern "C" void func_00536C40(int, Node *);
extern "C" void *memset(void *, int, unsigned);

/* Zero in the session settings means that no delivery mode was chosen. */
static inline bool isDefault(int delivery)
{
    return delivery == DELIVERY_DEFAULT;
}

extern "C" int func_00532EA0(Node *node, int port, int addr, int mode, int size, int delivery, int limit)
{
    Request req;

    if (node->handle == 0) {
        int reliable;

        if (isDefault(delivery) || delivery != DELIVERY_UNRELIABLE)
            reliable = 1;
        else
            reliable = 0;

        memset(&req, 0, sizeof(req));
        req.port = port;
        req.addr = addr;
        req.timeout = D_0064B4F8;
        req.mode = mode;
        req.size = size;
        req.reliable = reliable;
        req.limit = limit;
        req.onError = func_005366B8;
        req.onClose = func_00536758;
        req.onRecv = func_005368F8;
        req.onSent = func_00536A78;
        req.onState = func_00536C40;
        req.user = node;
        if (D_0064B4B8->open(&req, &node->handle) != 0) {
            D_0064B4B8->close(node->handle);
            node->handle = 0;
            return 0x25;
        }
    }
    return 0;
}
