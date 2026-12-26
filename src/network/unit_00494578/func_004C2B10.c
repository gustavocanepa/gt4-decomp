/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct Tbl { u8 *data; char p4[6]; u16 a,b; } Tbl;
typedef struct Head { char pad[0x50]; Tbl table; } Head;
int func_004BF2D0(ConversionContext *,int,u16 *,int,u16 *,int *);
short func_004C07F8(Head *,int,u16,int);
u8 *func_004C0740(short,Head *,int);
short func_004C37B0(ConversionContext *,unsigned int);
int func_004C3918(ConversionContext *,int,short);
int func_004C8ED0(u16 *);
int func_004C9368(u8 *,int);
int func_004C9580(unsigned int *,int);
int func_004C2B10(ConversionContext *self,u16 *name,unsigned int *filter,struct Run **ret) {
 u16 index;
 int count;
 int k,i,len,total,last,match;
 Head *head=(Head *)self->dictionary;
 len=func_004C8ED0(name);
 total=0;
 last=-1;
 if(len>=64) len=63;
 match=0;
 for(k=1;k<=len;k++) {
  int result=func_004BF2D0(self,0x300,name,k,&index,&count);
  struct Entry *out;
  struct Run *node;
  if(result<=0) return result;
  if(count<=0) continue;
  out=0;
  node=0;
  i=0;
  if(i<count) {
  Tbl *t=&head->table;
  do {
   short id=func_004C07F8(head,0x300,index,0);
   int off=id*20;
   int n=(t->a+t->b)*6;
   u8 *p=(u8*)(n+(int)(t->data+off));
   u8 *q=(u8*)(off+(int)(t->data+n));
   int tag=(q[0x10]<<8)|p[0x11];
   u8 *base;
   u8 *r;
   u8 *c;
   u8 cnt;
   u8 cur;
   int res;
   struct IndexedPayload *v;
   if(tag!=last) { match=func_004C9580(filter,tag); last=tag; }
   if(match==1) {
    base=func_004C0740(id,head,0x300);
    if(base) {
     r=(u8*)(off+(int)(t->data+(t->a+t->b)*6));
     c=r+0xc;
     cnt=*c+r[9];
     cur=*c;
     res=func_004C9368(base+r[0x12],r[0xd]+r[0xb]);
     if(res==0 || cnt!=cur) {
      if(!out) {
       out=(struct Entry*)func_004C8C20(self,count*16);
       if(!out) return 0x80000334;
       node=(struct Run*)func_004C8C20(self,16);
       if(!node) { func_004C8C38(self,out); return 0x80000334; }
       node->data=out;
       node->length=k;
       node->count=0;
       node->next=*ret;
       *ret=node;
      }
      out=&((struct Entry *)node->data)[node->count];
      v=&out->payload.indexed;
      total++;
      v->index=id;
      out->indexedState.state=0;
      v->length=cnt;
      v->outputLength=res;
      if(v->outputLength==0) {
       int off;
       u8 *data;
       int n;
       u8 *p;
       u8 *q;
       int mask;
       int hi;
       int lo;
       out->flags=id|0x800000;
       off=id*20;
       v->firstLength=0;
       v->secondLength=0;
       data=t->data;
       n=(t->a+t->b)*6;
       p=(u8*)(n+(int)(data+off));
       q=(u8*)(off+(int)(data+n));
       mask=p[0xf]&0x1f;
       hi=q[0x10]<<8;
       lo=p[0x11];
       v->position=lo|hi|(mask<<11);
      } else {
       int off;
       u8 *r;
       u8 *data;
       int n;
       u8 *p;
       u8 *q;
       out->flags=id|0x400000;
       v->firstLength=cur;
       off=id*20;
       r=(u8*)(off+(int)(t->data+(t->a+t->b)*6));
       v->secondLength=func_004C9368(base+r[0x12],r[0xd]);
       data=t->data;
       n=(t->a+t->b)*6;
       p=(u8*)(n+(int)(data+off));
       q=(u8*)(off+(int)(data+n));
       v->position=p[0xf]|(q[0xe]<<8);
      }
      out->indexedAdjustment=func_004C37B0(self,func_004C3918(self,0x300,id));
      node->count++;
     }
    }
   }
   i++;
   index++;
  } while(i<count);
  }
 }
 return total;
}
