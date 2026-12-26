#include "datagram_socket.h"
#include "types.h"
extern "C" int func_0052E188(MessageQueue *, u32 *);
extern "C" int func_0052E230(MessageQueue *, QueuedMessage **, u32);
extern "C" int func_0052D8B0(MessageQueue *, QueuedMessage *) throw();
extern "C" void *func_005A4724(void *, const void *, unsigned);
extern "C" int func_0052D9C8(MessageQueue *r, QueuedMessage **p, MessageBuffers *parts, u32 oldsize) {
 u32 available=0;
 int result=2;
 if (!r || !r->buffer || !r->head || !r->size) return 2;
 if (!*p) return 2;
 if (!parts) return result;
 if (!(u32)parts->size) return result;
 if (!(*p)->size) {
  result=func_0052E188(r,&available);
  if (result) return result;
  u32 size=(u32)parts->size;
  if (available >= size) {
  (*p)->size=size;
  (*p)->next=0;
  char *dst=(char *)(*p)->data;
  for(int i=parts->count-1;i>=0;i--) {
   if(parts->entries[i].data && parts->entries[i].size) {
    func_005A4724(dst,parts->entries[i].data,parts->entries[i].size);
    dst+=parts->entries[i].size;
   }
  }
  r->position+=((u32)parts->size+3)&~3;
  r->used+=((u32)parts->size+3)&~3;
  } else return 301;
 } else {
  if(r->position == (u32)((char *)*p+(((*p)->size+3)&~3)-(char *)r->buffer+8)) {
   available=0;
   result=func_0052E188(r,&available);
   if(result) return result;
   u32 size=(u32)parts->size;
   if(available >= size) {
    char *dst= *p ? (char *)(*p)->data+oldsize : (char *)oldsize;
    for(int i=parts->count-1;i>=0;i--) {
     func_005A4724(dst,parts->entries[i].data,parts->entries[i].size);
     dst+=parts->entries[i].size;
    }
    (*p)->size+=(u32)parts->size;
    r->position+=((u32)parts->size+3)&~3;
    r->used+=((u32)parts->size+3)&~3;
    if(r->position==r->size) r->position=0;
    return 0;
   }
  }
  result=func_0052E230(r,p,(u32)parts->size+(*p)->size+8);
  if(result) return result;
  QueuedMessage *b=(QueuedMessage *)((char *)r->buffer+r->position);
  b->next=(*p)->next;
  char *dst=0;
  if (b) dst=(char *)b->data;
  b->size=(u32)parts->size+(*p)->size;
  func_005A4724(dst,(*p)->data,oldsize);
  dst+=oldsize;
  for(int i=parts->count-1;i>=0;i--) {
   if(parts->entries[i].data && parts->entries[i].size) {
    func_005A4724(dst,parts->entries[i].data,parts->entries[i].size);
    dst+=parts->entries[i].size;
   }
  }
  (*p)->next=b;
  r->position+=((b->size+3)&~3)+8;
  r->used+=((b->size+3)&~3)+8;
  func_0052D8B0(r,*p);
  *p=b;
 }
 if(r->position==r->size) r->position=0;
 return 0;
}
