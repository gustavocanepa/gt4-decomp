extern "C" char D_0082E550[];
extern "C" void func_005769F0(int);
extern "C" void func_00576A28(int);
extern "C" void RefCounter__retainWeak(void*);
extern "C" void RefCounter__releaseWeak(void*);
inline void assign(void**p,void*object){if(object)RefCounter__retainWeak(object);if(*p)RefCounter__releaseWeak(*p);*p=object;}
extern "C" void func_0022F080(void*self,void*object){func_005769F0((int)D_0082E550);assign((void**)((char*)self+0x78),object);func_00576A28((int)D_0082E550);}
