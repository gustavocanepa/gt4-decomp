/* compiler: ee-gcc2.96-no-strict-aliasing */
struct KeyPressEvent { int head; void *vt; char pad[0x18]; int a,b; float x,y; int repeat; };
extern char D_0069BC28[],mKeyPressEvent__vtable[];
extern "C" void *func_00326750(unsigned int,int,const char *);
extern "C" void mWindowEvent__structor_0(KeyPressEvent *,int,int);
extern "C" void func_002A95E0(void *,KeyPressEvent **);
extern "C" void func_002AA7B0(void *,int) throw();
extern "C" void RefCounter__retain(int);
extern "C" void RefCounter__release(int);
extern "C" void MKeyPressEvent__script_new(int *result) {
    float zero = 0.0f;
    int eventHandle[4];
    KeyPressEvent *instance;
    KeyPressEvent **instanceAddress = &instance;
    KeyPressEvent *event = (KeyPressEvent *)func_00326750(0x34,4,D_0069BC28);
    mWindowEvent__structor_0(event,0,0);
    event->a = 0;
    event->b = 0;
    event->vt = mKeyPressEvent__vtable;
    event->x = zero;
    event->y = zero;
    event->repeat = 0;
    instance = event;
    func_002A95E0(eventHandle,instanceAddress);
    if (result != eventHandle) {
        int newObject = eventHandle[0];
        if (newObject) RefCounter__retain(newObject);
        int oldObject = *result;
        if (oldObject) RefCounter__release(oldObject);
        *result = newObject;
    }
    func_002AA7B0(eventHandle,2);
}
