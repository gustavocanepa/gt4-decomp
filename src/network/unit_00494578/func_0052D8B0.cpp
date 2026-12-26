#include "datagram_socket.h"
extern "C" int func_0052E120(MessageQueue *);
extern "C" int func_0052E300(MessageQueue *,QueuedMessage *,QueuedMessage **);
extern "C" int func_0052E3B8(MessageQueue *);
extern "C" int func_0052E428(MessageQueue *);
extern "C" int func_0052D8B0(MessageQueue *q,QueuedMessage *n) {
 QueuedMessage *prev=0;
 if (!q || !q->buffer || !q->head || !q->size) return 2;
 if (!n) return 2;
 if (n != q->head) {
  int r=func_0052E300(q,n,&prev);
  if(r) return r;
  QueuedMessage *p=prev;
  p->next=n->next;
  q->used=(q->used-((n->size+3)&~3)-8);
 } else {
  QueuedMessage *next=n->next;
  if (!next) {
   q->word0=0; q->position=0; q->used=0;
   int r=func_0052E120(q);
   if(r) return r;
  } else {
   q->head=next;
   q->used=q->used-((n->size+3)&~3)-8;
  }
 }
 int r=func_0052E3B8(q);
 if(r) return r;
 return func_0052E428(q);
}
