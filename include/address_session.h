#ifndef GT4_ADDRESS_SESSION_H
#define GT4_ADDRESS_SESSION_H

#include "list_request.h"
#include "peer_message.h"

/* The object that finds out this host's address and port as others see them. func_0053DFD8
 * allocates it and its owner record, func_0053EFD0 runs one step of it. Asking a server is one way
 * (func_0053ECE8 sends the request, func_0053D7F8 waits for the reply); the other states ask the
 * router over UPnP. All names are inferred. */

/* Sent to the server. func_0053ECE8 and func_0053D7F8 set only `kind`, func_0053DA30 only the last
 * byte; the others go out as they are. */
enum { REQUEST_ADDRESS = -28 };
typedef struct AddressRequest {
    char unknown0, unknown1;
    signed char kind;
    char unknown3;
} AddressRequest;

/* Cases of func_0053EFD0; only the ones used here are named. */
enum SessionState {
    SESSION_IDLE = 0, SESSION_STATUS = 4, SESSION_EXTERNAL_ADDRESS = 5,
    SESSION_MAPPING_COUNT = 6, SESSION_ADD_MAPPING = 7, SESSION_WAIT_ADDRESS = 10
};
/* Also holds the errors of the socket library. */
enum SessionResult { SESSION_OK = 0, SESSION_TIMEOUT = 0xD6D9, SESSION_WRONG_SENDER = 0xD6DF };

struct Session;
/* Ends a UPnP request; the last argument is the owner's mode. */
typedef void (*RequestCallback)(struct Session *session, int error, int mode);
typedef void (*StatusCallback)(struct Session *, int error, int mode, int status);
typedef void (*ExternalAddressCallback)(struct Session *, int error, int mode, PeerAddressBits address);
typedef void (*MappingCountCallback)(struct Session *, int error, int mode, unsigned count);
/* Ends the request to a server. */
typedef void (*AddressCallback)(struct Session *session, enum SessionResult result, PeerAddress address,
                                int port);
typedef void (*SessionDoneCallback)(struct Session *session, int error, int mode,
                                    PeerAddressBits address, int port, void *context);

typedef struct SessionOwner {
    NetSocket *socket;          /* of the UPnP request */
    int handle;
    int mode;
    unsigned int step;          /* cases of func_0053DAC0 */
    TimeStamp timer;
    char pad18[0x203C - 0x18];
    int small;                  /* mode 0x800 instead of 0x1000 */
    int retried;
    char pad2044[0x2050 - 0x2044];
    RequestCallback ended1, ended2, ended3;     /* of states 1 to 3 */
    StatusCallback statusResult;
    ExternalAddressCallback externalAddressResult;
    MappingCountCallback mappingCountResult;
    RequestCallback addedMapping;
    char pad206C[0x2074 - 0x206C];
    AddressCallback finished;
    /* The datagram socket's callback, func_0052D0E8. */
    SessionDoneCallback done;
    char pad207C[0x2E7C - 0x207C];
} SessionOwner;

typedef struct Session {
    NetSocket *socket;
    PeerAddress local;
    PeerAddress address;        /* this host as the server sees it */
    int localPort;
    int port;
    PeerAddress server;
    int serverPort;
    enum SessionResult result;
    TimeStamp timer;
    unsigned int requests;
    int hasAddress;
    enum SessionState state;
    int word40;
    SessionOwner *owner;
    int word48;
    void *context;
} Session;

/* The sizes func_0053DFD8 allocates. */
typedef char SessionSizeCheck[sizeof(Session) == 0x50 ? 1 : -1];
typedef char SessionOwnerSizeCheck[sizeof(SessionOwner) == 0x2E7C ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif

int func_0053A878(void *now);
int func_0053A890(void *timer, unsigned int *elapsed);

void func_0053DF70(Session *session, enum SessionResult result, PeerAddress address, int port);
int func_0053ECE8(Session *session, PeerAddress server, int serverPort, AddressCallback finished);
int func_0053EF68(Session *session);
int func_0053EFA0(Session *session);

#ifdef __cplusplus
}
#endif

#endif
