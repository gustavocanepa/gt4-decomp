#include "peer_message.h"
extern "C" int func_005224D0(PeerAddressBits address) {
    PeerAddress a;
    a.value = address;
    return a.words[0] == 0;
}
