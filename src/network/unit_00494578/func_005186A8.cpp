/* compiler: ee-gcc2.96-nsa-g */
#include "stream_record.h"

/* Sends the data waiting in the local player's streams (inferred). Each open stream is given at
 * most one message (type 0xE), of no more than its chunk size and 0xFF bytes, and only when that
 * stays within its byte rate, plus 2%, for the time since the last one. A stream that is marked
 * as closing and has nothing left to send is released and announced with func_00518540. */
struct Session { char pad[0x104]; unsigned int id; };
struct StreamRange { char pad[0x10]; unsigned int start, count; };
struct State { char pad[0xA5F8]; int hosted[16]; };
struct Clock { char pad[0x5C]; int now; };
extern Session *D_00854150;
extern State *D_0064B4B4;
extern Clock *D_0064B47C;
extern char D_00853E38[];
extern "C" StreamRange *func_0051B8A8(Session *, unsigned int);
extern "C" int func_00515F98(unsigned int *, Session *);
extern "C" StreamRecord *func_00515EE8(unsigned int);
extern "C" int func_00538530(void *, unsigned int *);
extern "C" int func_00518418(char *, int, int);
extern "C" int func_00532588(Session *, unsigned int, int, int, char *);
extern "C" int func_005380D8(void *, unsigned int);
extern "C" int func_00538418(void *, int);
extern "C" void *func_005A4724(void *, const void *, unsigned int);
extern "C" void func_00531738(void *);
extern "C" int func_00538068(void *);
extern "C" void func_00518540(unsigned int, unsigned int);

extern "C" void func_005186A8(void) {
    unsigned int host = 0x100;
    unsigned int waiting;
    unsigned int i;
    Session *session = D_00854150;
    if (session == 0) return;
    StreamRange *range = func_0051B8A8(session, session->id);
    if (range == 0) return;
    if (range->start >= 0x200) return;
    if (func_00515F98(&host, session) != 0) return;
    if (host >= 0x40) return;
    for (i = 0; i < range->count; i++) {
        unsigned int index = i + range->start;
        StreamRecord *record = func_00515EE8(index);
        if (record == 0) continue;
        if (record->state != 2) continue;
        unsigned int target = record->owner;
        if (D_0064B4B4->hosted[record->type] && session->id != host) {
            if (record->viaHost) target = host;
        }
        /* Defensive embedded-stream check retained by the original compiler.
         * The same comparison against record + 0x2C occurs in 00518620 and
         * 00518C80; for a valid record this cannot reject it. The exact
         * original source spelling is not known. */
        if (&record->stream == 0) continue;
        waiting = 0;
        if (func_00538530(&record->stream, &waiting) != 0) continue;
        if (waiting != 0) {
            int elapsed = D_0064B47C->now - record->stamp;
            unsigned int chunk = record->chunk < waiting ? record->chunk : waiting;
            unsigned int length;
            if (chunk < 0x100) length = chunk;
            else length = 0xFF;
            waiting = length;
            /* Bytes to send: the data alone for the rate check, then with the packet header. */
            unsigned int size = length;
            if (size * 1000 < record->rate * elapsed * 1.02) {
                size = func_00518418(D_00853E38, index, size);
                if (func_00532588(session, target, 0xE, size, D_00853E38) == 0) {
                    record->stamp = D_0064B47C->now;
                    func_005380D8(&record->stream, waiting);
                    func_00538418(&record->stream, 1);
                    func_005A4724(record->base, record->stream.data, record->stream.capacity);
                }
            }
        } else if (record->closing != 0) {
            func_00531738(&record->base);
            func_00538068(&record->stream);
            record->base = 0;
            record->state = 1;
            func_00518540(target, index);
        }
    }
}
