#include "sync_chunk.h"
extern SyncChunkEntry D_0086A8D8[64];
extern "C" char *func_005316F8(unsigned) throw();
extern "C" void func_00531738(void *);
extern "C" SyncChunkEntry *func_00537C20(SyncSession *owner,int id,SyncChunkPacket *in) {
 unsigned freeIndex=-1;
 SyncChunkEntry *result=0;
 if (!((unsigned)(id+1)<65 || id==65535)) {
     return result;
 }
 for(unsigned i=0;i<64;i++) {
  SyncChunkEntry *e=&D_0086A8D8[i];
  switch(e->state) {
   case 2: {
    if(owner==D_0086A8D8[i].key.owner && id==D_0086A8D8[i].key.id && in->count==D_0086A8D8[i].count && in->length==D_0086A8D8[i].length && in->kind==(unsigned char)D_0086A8D8[i].key.kind && in->row==D_0086A8D8[i].key.row && in->column==D_0086A8D8[i].key.column) result=e;
   } break;
   case 0:
    if(freeIndex==-1U) freeIndex=i;
    break;
   default: {
    func_00531738(&D_0086A8D8[i].data);
    func_00531738(&D_0086A8D8[i].flags);
    e->state=0;
    freeIndex=(freeIndex==-1U) ? i : freeIndex;
   }
  }
 }
 if(!result && freeIndex!=-1U) {
  unsigned short size=in->count;
  result=&D_0086A8D8[freeIndex];
  result->state=2;
  result->key.owner=owner;
  result->count=size;
  unsigned len=in->length;
  result->key.id=id;
  result->total=0;
  result->length=len;
  result->key.kind=in->kind;
  result->key.row=in->row;
  result->key.column=in->column;
  result->data=func_005316F8(in->length);
  result->flags=(unsigned char *)func_005316F8(in->count);
  if(!result->data || !result->flags) {
   func_00531738(&result->data);
   func_00531738(&result->flags);
   result->state=0;
   result=0;
  }
 }
 return result;
}
