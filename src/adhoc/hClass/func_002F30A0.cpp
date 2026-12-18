/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void hString__initHandleFromCast(void *,void *);
extern "C" void hStringHandle__destroy(void *,int);
extern "C" void hClass__initHandleFromCast(void *,void *) throw();
extern "C" void hClassHandle__destroy(void *,int) throw();
extern "C" void func_002F2E80(void *,void *,int) throw();
extern "C" int adhoc__returnArgument0_002F3A48(int);
extern "C" int adhoc__forwardToHObject_GetClassID();
extern "C" void *adhoc__add0x10ToInput_00314920(void *);
extern "C" int HSymID__GetID(void *);
extern "C" void func_002F30A0(void *arg0,void *arg1,int n,char *arg3) {
    void *copy[4];
    int tmp[4];
    int sym[4];
    int *pt;
    int value;
    int *ps;
    hString__initHandleFromCast(copy,arg3);
    if(n==2) {
        pt=tmp;
        hClass__initHandleFromCast(pt,arg3+4);
        value=adhoc__returnArgument0_002F3A48(pt[0]);
        hClassHandle__destroy(pt,2);
    } else {
        value=adhoc__forwardToHObject_GetClassID();
        pt=tmp;
    }
    hClass__initHandleFromCast(pt,arg1);
    ps=sym;
    *ps=HSymID__GetID(adhoc__add0x10ToInput_00314920(copy[0]));
    func_002F2E80(pt,ps,value);
    hClassHandle__destroy(pt,2);
    hStringHandle__destroy(copy,2);
}
