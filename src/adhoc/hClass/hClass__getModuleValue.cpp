/* compiler: ee-gcc2.96-no-strict-aliasing */
extern int HSymbol__special_new_002F3AA0;
struct VEntry { short delta, index; void (*fn)(void *, int *, int *); };
struct Obj { int unk0; char *vt; };
extern "C" void hModule__findModuleValue(void *,int *,int *);
extern "C" Obj *adhoc__readWordAt0x2C(void *);
extern "C" void func_00305F80(void *,int *,int *);
extern "C" void hClass__getModuleValue(void *self,int *a,int *b) {
    hModule__findModuleValue(self,a,b);
    if (*a) return;
    if (*b==HSymbol__special_new_002F3AA0) return;
    Obj *p=adhoc__readWordAt0x2C(self);
    if(p) {
        VEntry *e=(VEntry *)(p->vt+0x198);
        e->fn((char *)p+e->delta,a,b);
        func_00305F80(self,b,a);
    }
}
