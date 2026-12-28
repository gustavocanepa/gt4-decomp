#include "peer_message.h"
#include "sync_session.h"

typedef struct Record {
    int port;
    PeerAddress address;
} Record;

void *func_00535A18(unsigned int);
int func_00535F28(void *, int *);

/* Answers a query for this machine's id with a {port, address} record, sent as a 0x14 message to
 * the address in the settings. The record holds the pair at 0x50 of the settings when its port is
 * set and the address func_00530F98 finds otherwise; the message port replaces the port when
 * func_00535F28 sets the flag. Always returns 4, taken to be the
 * number of query bytes used, as the sibling handler func_00530630 returns its packet's length. */
int func_00537188(SyncSession *arg0, int arg1, int arg2, void *payload)
{
    int *queriedId = (int *)payload;
    PeerAddress to;
    Record record;
    int flag = 0;
    NetworkSettings *settings;
    int port;

    if (func_00535F28(func_00535A18(0), &flag) != 0)
        return 4;
    func_00531C78(&to);
    settings = D_0064B47C;
    port = settings->port58;
    if ((port == 0 && flag == 0) || *queriedId != settings->id)
        return 4;
    if (port)
        record.address = settings->address50;
    else
        func_00530F98(&record.address);
    if (flag)
        record.port = D_0064B47C->messagePort;
    else
        record.port = D_0064B47C->port58;
    func_00531F40(0, to, 0, 0x14, sizeof(record), &record);
    return 4;
}
