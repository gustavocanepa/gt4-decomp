extern char D_0082E7C0[];
extern "C" void libstream__pass1AsArg1_005769F0(void*);extern "C" void libstream__pass1AsArg1_00576A28(void*);extern "C" void RefCounter__retainWeak(void*);extern "C" void RefCounter__releaseWeak(void*);
extern "C" void func_00235C80(char* self,void* value){libstream__pass1AsArg1_005769F0(D_0082E7C0);void** ref=(void**)(self+200);if(value)RefCounter__retainWeak(value);if(*ref)RefCounter__releaseWeak(*ref);*ref=value;libstream__pass1AsArg1_00576A28(D_0082E7C0);}
