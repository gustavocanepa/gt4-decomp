/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Stream event queue callback. A message of type 1 takes a free node from the
   object's two-entry pool, copies the message body into it and inserts it into
   the object's tail queue, kept sorted by the 64-bit time key (before the first
   node with a larger key, at the tail otherwise). A message of type 2 finds the
   node whose id matches, unlinks it and returns it to the pool. Both paths run
   under the object's semaphore and then call func_005654E0 to service the
   queue. Other message types are ignored. Always returns 0. */
#include "types.h"

struct Event {
    s32 id;
    s32 pad;
    u64 time;
};

struct Msg {
    s32 pad0;
    s32 type;
    Event ev;
};

struct Node;

struct Link {
    Node *next;
    Node **prev;
};

struct Node {
    s32 used;
    s32 pad;
    Event ev;
    Link link;
};

struct Queue {
    Node *first;
    Node **last;

    void insertHead(Node *elm) {
        elm->link.next = first;
        if (first != 0)
            first->link.prev = &elm->link.next;
        else
            last = &elm->link.next;
        first = elm;
        elm->link.prev = &first;
    }
    void insertTail(Node *elm) {
        elm->link.next = 0;
        elm->link.prev = last;
        *last = elm;
        last = &elm->link.next;
    }
    static void insertBefore(Node *listelm, Node *elm) {
        elm->link.prev = listelm->link.prev;
        elm->link.next = listelm;
        *listelm->link.prev = elm;
        listelm->link.prev = &elm->link.next;
    }
    void remove(Node *elm) {
        if (elm->link.next != 0)
            elm->link.next->link.prev = elm->link.prev;
        else
            last = elm->link.prev;
        *elm->link.prev = elm->link.next;
    }
};

struct Obj {
    Queue queue;
    Node nodes[2];
    s32 mode;
    s32 slot[2];
    s32 flag[2];
    s32 sema;
};

extern "C" Node *func_00565870(Obj *self);
extern "C" void func_005658B0(Obj *self, Node *node);
extern "C" void func_005654E0(Obj *self);
extern "C" void func_00578500(s32 sema);
extern "C" void func_00578480(s32 sema);

extern "C" s32 func_00565338(Obj *self, void *src, Msg *msg)
{
    s32 type = msg->type;
    Event *ev = &msg->ev;
    u64 time = ev->time;
    s32 id = ev->id;
    Node *n;

    if (type != 1 && type != 2)
        return 0;

    func_00578500(self->sema);
    switch (type) {
    case 1: {
        Node *node = func_00565870(self);
        node->ev = *ev;
        if (self->queue.first == 0) {
            self->queue.insertHead(node);
            break;
        }
        for (n = self->queue.first; n != 0; n = n->link.next) {
            if (time < n->ev.time) {
                Queue::insertBefore(n, node);
                goto done;
            }
        }
        self->queue.insertTail(node);
        break;
    }
    case 2:
        for (n = self->queue.first; n != 0; n = n->link.next) {
            if (n->ev.id == id) {
                self->queue.remove(n);
                func_005658B0(self, n);
                break;
            }
        }
        break;
    }
done:
    func_005654E0(self);
    func_00578480(self->sema);
    return 0;
}
