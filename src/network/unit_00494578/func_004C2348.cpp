/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"
typedef unsigned char u8;
typedef unsigned short u16;
struct Tbl { u8 *data; char p4[6]; u16 a,b; };
struct Head { char pad[0x50]; Tbl table; };
extern "C" int func_004BF2D0(ConversionContext *,int,u16 *,int,u16 *,int *) throw();
extern "C" short func_004C07F8(Head *,int,u16,int) throw();
extern "C" short func_004C37B0(ConversionContext *,unsigned int);
extern "C" int func_004C3918(ConversionContext *,int,short);
extern "C" int func_004C8ED0(u16 *);
extern "C" int func_004C9580(unsigned int *,int);
extern "C" int func_004C2348(ConversionContext *self,u16 *name,unsigned int *filter,Entry **ret) {
 u16 index;
 int count;
 count=0;
 index=0;
 Head *head=(Head *)self->dictionary;
 int len=func_004C8ED0(name);
 int result;
 if(len>=64) { count=0; result=0; }
 else result=func_004BF2D0(self,0x300,name,func_004C8ED0(name),&index,&count);
 if(result<0) return result;
 if(count==0) { *ret=0; return 0; }
 Entry *alloc=(Entry *)func_004C8C20(self,count*16);
 *ret=alloc;
 if(!alloc) return 0x80000333;
 result=count;
 Entry *out=alloc;
 int i=0;
 if(i<count) {
 Tbl *t=&head->table;
 do {
 short id=func_004C07F8(head,0x300,index,0);
 int off=id*20;
 int n=(t->a+t->b)*6;
 u8 *p=(u8*)(n+(int)(t->data+off));
 u8 *q=(u8*)(off+(int)(t->data+n));
 if(q[0x13]==0 && func_004C9580(filter,(q[0x10]<<8)|p[0x11])==1) {
 IndexedPayload *v=&out->payload.indexed;
 out->indexedState.state=0;
 v->index=id;
 u8 *r=(u8*)(off+(int)(t->data+(t->a+t->b)*6));
 v->length=r[0xc]+r[9];
 u8 *base=t->data;
 int n=(t->a+t->b)*6;
 u8 *p=(u8*)(n+(int)(base+off));
 u8 *q=(u8*)(off+(int)(base+n));
 int mask=p[0xf]&0x1f;
 int hi=q[0x10]<<8;
 int lo=p[0x11];
 v->outputLength=0;
 v->position=lo|hi|(mask<<11);
 out->flags=id|0x800000;
 v->firstLength=0;
 v->secondLength=0;
 out->indexedAdjustment=func_004C37B0(self,func_004C3918(self,0x300,id));
 out++;
 } else result--;
 i++;
 index++;
 } while(i<count);
 }
 if(result<=0) {
 func_004C2030(self,*ret);
 result=0;
 *ret=0;
 }
 return result;
}
