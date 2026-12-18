/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Script method getEntryCarCode(entry): returns a two-element script array built from the 0x68-byte entry record number args[0] (virtual slot +0x58 gives the integer): element 0 is the code string stored at +0xE0 of the record, element 1 the number at +0x48 of the record at +0xD8 (the car code and some per-entry value; what the second one means is not determined). Result is assigned into *out. */
typedef int s32;
struct Rep { s32 len,cap,ref,sel; };
struct Str { char *p; char pad[12]; };
struct Name { const char *name; };
struct VEntry { short delta,index; int (*fn)(void *); };
struct Obj { void *f0; char *vtbl; };
extern Rep D_00659FA8;
extern "C" void mGame__initHandleFromCast(void *,void *) throw();
extern "C" void mGameHandle__destroy(void *,int) throw();
extern "C" void hArray__allocateHandle_002EFC48(void *,int);
extern "C" s32 *HArray__operator_index(void *,int);
extern "C" void hArrayHandle__destroy(void *,int);
extern "C" void HInt__dtor(void *,int);
extern "C" void adhoc__boxInt(void *,s32);
extern "C" void hStringHandle__destroy(void *,int);
extern "C" void hString__allocateHandle(void *,void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" char *func_005C2560(Rep *);
extern "C" int func_0057F260(const char *) throw();
extern "C" void *func_005C2630(void *,int,int,const char *,int);
extern "C" Name *typeInfo__Char();
extern "C" void adhoc__deallocateAligned(void *,int,int,const char *);
static inline void assign(s32 *dst,s32 *src) {
    if(dst!=src) { s32 n=*src; if(n) RefCounter__retain(n); s32 o=*dst; if(o) RefCounter__release(o); *dst=n; }
}
static inline void release(Str *s) {
    Rep *q=(Rep *)(s->p-16);
    if(--q->ref==0) { s32 size=q->cap+16; adhoc__deallocateAligned(q,size,4,typeInfo__Char()->name); }
}
extern "C" void MGame__getEntryCarCode(s32 *out,void *object,int argCount,Obj **args) {
    s32 array[4]; s32 element[4]; Str codeStr;
    if(argCount>0) {
        mGame__initHandleFromCast(array,object);
        Obj *entryArg=*args;
        VEntry *indexSlot=(VEntry *)(entryArg->vtbl+0x58);
        char *entryRecord=*(char **)((char *)array[0]+0x10);
        entryRecord+=indexSlot->fn((char *)entryArg+indexSlot->delta)*0x68;
        mGameHandle__destroy(array,2);
        hArray__allocateHandle_002EFC48(array,2);
        char *entryHeader=entryRecord+0xD8;
        s32 *slot=HArray__operator_index(array,0);
        char *source=entryRecord+0xE0;
        Str *codeStrPtr=&codeStr;
        Rep *emptyRep=&D_00659FA8;
        char *chars;
        if(emptyRep->sel) chars=func_005C2560(emptyRep);
        else { chars=(char *)(emptyRep+1); emptyRep->ref++; }
        codeStrPtr->p=chars;
        func_005C2630(codeStrPtr,0,-1,source,func_0057F260(source));
        source=(char *)element;
        hString__allocateHandle(source,codeStrPtr);
        assign(slot,(s32 *)source);
        hStringHandle__destroy(source,2);
        release(codeStrPtr);
        slot=HArray__operator_index(array,1);
        adhoc__boxInt(source,*(s32 *)(entryHeader+0x48));
        assign(slot,(s32 *)source);
        HInt__dtor(source,2);
        assign(out,array);
        hArrayHandle__destroy(array,2);
    }
}
