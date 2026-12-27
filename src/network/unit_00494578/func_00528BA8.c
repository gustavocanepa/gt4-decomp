#include "datagram_socket.h"
#include "network_memory.h"
#include "session_key.h"

/* Opens a datagram socket from `config` (names are inferred). Zero settings get a default. On success the
   socket goes to *out and 0 is returned. Otherwise what was made is released and the result is 2 for a missing
   argument or callback, 100 when memory runs out, or the error of the step that failed. */
int func_00528BA8(DatagramSocket **out, DatagramConfig *config)
{
    int key[0x10];
    DatagramSocket *socket = 0;
    int error;
    int r;

    if (!out) return 2;
    *out = 0;
    if (!config->onDatagram) return 2;
    if (!config->onEvent) return 2;
    if (!config->onData) return 2;

    /* One pass: every failure leaves the block for the cleanup below it. */
    do {
        func_00538BF8((void **)&socket, sizeof(DatagramSocket));
        if (!socket) { error = 100; break; }
        socket->peerCount = config->peerCount;
        socket->queueSizes[0] = config->queueSizes[0];
        socket->queueSizes[1] = config->queueSizes[1];
        socket->maxSize = config->maxSize;
        socket->timeout = config->timeout;
        socket->word64 = config->word18;
        socket->port = config->port;
        socket->onDatagram = config->onDatagram;
        socket->onEvent = config->onEvent;
        socket->onData = config->onData;
        socket->context = config->context;
        if (!socket->peerCount) socket->peerCount = 1;
        if (!socket->queueSizes[0]) socket->queueSizes[0] = 0x1000;
        if (!socket->queueSizes[1]) socket->queueSizes[1] = 0x1000;
        if (!socket->maxSize) socket->maxSize = 0x5A8;
        if (!socket->timeout) socket->timeout = 30;
        socket->id = func_00528940(0x3FF);
        socket->sequence = func_00528940(0xFFFF);
        func_00538BF8((void **)&socket->peers, socket->peerCount * sizeof(DatagramPeer));
        if (!socket->peers) { error = 100; break; }
        r = func_0052D448(&socket->received, socket->queueSizes[1]);
        if (r) { error = r; break; }
        if (config->broadcast) {
            r = func_0052D448(&socket->broadcast, socket->queueSizes[0]);
            if (r) { error = r; break; }
        }
        error = func_0052CF60(socket);
        if (error) break;
        if (D_0064B710) {
            func_00538760(-1, config->key);
            D_0064B710->addUser(-1, 0, 0);
            D_0064B710->makeKey(key);
            D_0064B710->setKey(-1, socket->peerCount, key);
            D_0064B710->setCurrentKey(-1, socket->peerCount);
        }
        *out = socket;
        func_0053A878(&socket->broadcastSent);
        return 0;
    } while (0);
    func_00528E38(socket);
    return error;
}
