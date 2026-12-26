/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"
typedef unsigned char u8;
struct Data { unsigned w[10]; };
struct Info { char pad[12]; Data *data; void *table; };
struct Base { char pad[0x2c]; Info info; };
extern "C" int func_004C33A0(Info *,const unsigned short *,u8 **,u8 **);
extern "C" int func_004C9580(unsigned *,int);
extern "C" void func_004C3190(void *,u8 *,unsigned short *);
extern "C" int func_004C8DB8(const unsigned short *,const unsigned short *,int);
extern "C" void *func_004C4070(void *,const void *,unsigned);
extern "C" void func_004C94A0(unsigned *,const unsigned *,const unsigned *);
extern "C" int func_004C2F48(ConversionContext *obj,const unsigned short *code,unsigned *bits,int add,Run **head) {
 unsigned short buf[16];
 u8 *cur,*end;
 int count=0;
 Info *info=&((Base *)obj->dictionary)->info;
 if(func_004C33A0(info,code,&cur,&end)!=0) return 0;
 while(cur<end) {
  if(func_004C9580(bits,(cur[4]<<8)|cur[5])==1) {
   int len=cur[3];
   func_004C3190(info->table,cur,buf);
   if(func_004C8DB8(buf,code,len)==0) {
    Run *n=*head;
    Prefix *item=0;
    while(n) {
     if(n->length==len+add) { item=(Prefix *)n->data; break; }
     n=n->next;
    }
    if(item==0) {
     item=(Prefix *)func_004C8C20(obj,sizeof(Prefix));
     if(item==0) return 0x80000324;
     len+=add;
     func_004C4070(item->allowed,&info->data[cur[6]],0x28);
     item->length=len;
     Run *node=(Run *)func_004C8C20(obj,sizeof(Run));
     if(node==0) { func_004C8C38(obj,item); return 0x80000324; }
     node->data=item;
     node->length=len;
     node->count=1;
     node->next=*head;
     *head=node;
     count++;
    } else {
     func_004C94A0(item->allowed,item->allowed,info->data[cur[6]].w);
    }
   }
  }
  cur+=7;
 }
 return count;
}
