#include "stream_record.h"
extern "C" StreamRecord *func_00515EC8(unsigned int) throw();
extern "C" int func_0051A4E8(unsigned int count) {
    if (count >= 512) return -1;
    for (int i=0; i<(int)(512-count); i++) {
        StreamRecord *p=func_00515EC8(i);
        if (p && !p->state) {
            int good=1;
            for (int j=i+1; j<(int)(i+count); j++) {
                if (func_00515EC8(j)->state) { good=0; break; }
            }
            if (good) return i;
        }
    }
    return -1;
}
