#include "sync_entry.h"
extern "C" char *func_005316F8(unsigned int);
extern "C" StreamRecord *func_00515EE8(unsigned int index) {
 if (index < 512) {
  if (!D_00854038.streams) {
   D_00854038.streams = (StreamRecord *)func_005316F8(0x8800);
   if (!D_00854038.streams) return 0;
   for (unsigned int i = 0; i < 512; i++) D_00854038.streams[i].state = 0;
  }
  return D_00854038.streams + index;
 }
 return 0;
}
