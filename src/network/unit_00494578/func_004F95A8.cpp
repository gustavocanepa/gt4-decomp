/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "sync_entry.h"
extern "C" void func_004F8820(void *, int) throw();
extern "C" int func_00515638();
extern "C" int func_005156B0(int *,int,int,int,int,const SyncFieldOptions *);
extern "C" int func_00515BE8(unsigned int *,const char *,int);
extern "C" int func_00515C68(unsigned int,SyncLayoutCallback,SyncLayoutChangeCallback,SyncLayoutCallback);
extern "C" int func_004F95A8(void *self, SyncLayoutDesc *desc, int flag, SyncLayoutCallback cb1, SyncLayoutChangeCallback cb2, SyncLayoutCallback cb3) {
    SyncFieldOptions options;
    int handle;
    int r;
    int i=0;
    options.period=45;
    options.mode=1;
    options.condition.threshold=0;
    options.flags=flag;
    func_00515638();
    for (;i<desc->count;i++) {
        SyncLayoutRow *row=(SyncLayoutRow *)(i*16+(int)desc->rows);
        r=func_005156B0(&handle,row->offset,row->stride,row->type,row->count,&options);
        if(r) { func_004F8820(self,r); return -1; }
    }
    r=func_00515BE8((unsigned int *)&handle,desc->name,desc->size);
    if(r) { func_004F8820(self,r); return -1; }
    r=func_00515C68(handle,cb1,cb2,cb3);
    if(r) { func_004F8820(self,r); return -1; }
    return handle;
}
