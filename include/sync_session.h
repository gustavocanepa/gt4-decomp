#ifndef GT4_SYNC_SESSION_H
#define GT4_SYNC_SESSION_H

struct SyncSession;

/* Passed to the session's callback when an entry's holder changes, and (without type) to the one
 * that is asked first. */
typedef struct SyncHolderEvent {
    struct SyncSession *session;
    int holder;                 /* player, -1 for none */
    int id;                     /* of the entry */
    int type;                   /* answer to a request (1: granted), or 4: released */
    void *context;
} SyncHolderEvent;
typedef struct SyncHolderRequest {
    struct SyncSession *session;
    int holder;
    int id;
    void *context;
} SyncHolderRequest;

/* The part of the network session the shared-data functions use; its full size is not known. */
/* The peer fields read by the synchronization handlers. The full peer record is not known. */
typedef enum SyncPeerState { SYNC_PEER_0=0, SYNC_PEER_1=1, SYNC_PEER_2=2, SYNC_PEER_3=3, SYNC_PEER_4=4, SYNC_PEER_5=5 } SyncPeerState;
typedef unsigned long long SyncPeerAddressBits __attribute__((aligned(4)));
typedef struct SyncPeerKey { unsigned int lo, hi; } __attribute__((packed)) SyncPeerKey;
typedef union SyncPeerAddress {
    SyncPeerAddressBits value;
    SyncPeerKey key;
} SyncPeerAddress;

typedef struct SyncPeer {
    union { SyncPeerAddress address; SyncPeerKey key; };
    int word8;
    SyncPeerState state;
    unsigned int word10, word14;
    unsigned short port;
    unsigned short pad1A;
    unsigned int word1C;
    int word20;
    int word24;
    int informed;
} SyncPeer;

typedef struct SyncPeerEvent {
    struct SyncSession *session;
    int id;
    char *name;
    SyncPeerState kind;
    int wordC;
    void *context;
} SyncPeerEvent;

/* Peer removal event: the address output is valid for the duration of the callback. */
typedef struct SyncPeerRemovedEvent {
    struct SyncSession *session;
    unsigned int id;
    void *address;
    int wordC, word10;
    void *context;
} SyncPeerRemovedEvent;

typedef struct SyncSession {
    SyncPeer *peers[64];
    SyncPeer *localPeer;
    int id;                     /* local player, 0x100 for none */
    int hostId;
    char pad10C[0x134 - 0x10C];
    void (*onPeer)(SyncPeerEvent *);
    void *peerContext;
    void (*onPeerRemoved)(SyncPeerRemovedEvent *);
    void *peerRemovedContext;
    int word144, word148, word14C;
    int peerCount;
    int word154, word158;
    int slotIndex;
    char pad160[4];
    void *transport;
    int (*onHolder)(SyncHolderEvent *event);
    void *holderContext;
    int (*acceptHolder)(SyncHolderRequest *request); /* returns 1 to agree */
    void *acceptContext;
} SyncSession;

typedef char SyncPeerSizeCheck[sizeof(SyncPeer) == 0x2C ? 1 : -1];
typedef char SyncSessionSizeCheck[sizeof(SyncSession) == 0x178 ? 1 : -1];

#endif
