struct S{char pad[0x7c];void *value;};
extern "C" char D_0082E550[];
extern "C" void libstream__pass1AsArg1_005769F0(void*),libstream__pass1AsArg1_00576A28(void*),RefCounter__retainWeak(void*),RefCounter__releaseWeak(void*);
extern "C" void func_0022F178(S*self,void *value){libstream__pass1AsArg1_005769F0(D_0082E550);void **slot=&self->value;if(value)RefCounter__retainWeak(value);if(*slot)RefCounter__releaseWeak(*slot);*slot=value;libstream__pass1AsArg1_00576A28(D_0082E550);}
