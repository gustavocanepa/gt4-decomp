#include "player_range.h"
/* Table of 64 pointers, one per player; func_0051B858 allocates it. */
extern PlayerRange **D_00863770;
extern "C" char *func_005316F8(unsigned);
extern "C" PlayerRange *func_0051B968(void *session,unsigned i) {
 if(i<64) {
  if(!session)return 0;
  PlayerRange *r=(PlayerRange *)func_005316F8(sizeof(PlayerRange));D_00863770[i]=r;return r;
 }
 return 0;
}
