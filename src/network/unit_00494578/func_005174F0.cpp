#include "peer_message.h"
#include "sync_entry.h"
extern SyncRecord D_0085C330[16];
extern "C" int func_005182D8(SyncEntry *,int,unsigned char);
extern "C" void *func_005A4724(void *,const void *,unsigned int);
extern "C" int func_005174F0(SyncEntry *self,int arg,unsigned char force,unsigned char *mask,unsigned char *out,unsigned int *used) {
    int result=0;
    unsigned char count=0;
    if(!out) return result;
    if(!used) return result;
    if(!self) return result;
    if(self->layout>=16) return result;
    {
    SyncRecord *rec=D_0085C330+self->layout;
    if(!rec) return result;
    {
    for(unsigned char i=0;i<rec->count;i++) {
      if(*used>=0x1ff) continue;
      SyncField *f=rec->fields[i];
      if(!f) continue;
      int *bits; unsigned int shift;
      if(i<32) { bits=&self->maskLow;shift=i; }
      else {bits=&self->maskHigh;shift=i>>1;}
      char *src,*dst;
      if((*bits>>shift)&1) {
        unsigned int off=rec->offsets[i];
        src=self->data+off;dst=self->previous+off;
      } else {
        if(!f->options.mode) continue;
        if(!force && self->fieldStamps[i]+f->options.period>=D_0064B47C->time) continue;
        unsigned int off=rec->offsets[i];
        src=self->data+off;dst=self->previous+off;
        if(!func_005182D8(self,arg,i)) continue;
      }
      if(0x1fe - *used<f->stride*f->count+1) continue;
      *out=i;out++;
      *used+=1;
      func_005A4724(out,src,f->stride*f->count);
      unsigned int size=f->stride*f->count;
      count++;
      out+=size;*used+=size;
      *mask|=f->options.flags;
      func_005A4724(dst,src,f->stride*f->count);
      self->fieldStamps[i]=D_0064B47C->time;
    }
    result=count;
    }
    }
    return result;
}
