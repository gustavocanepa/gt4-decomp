extern int HSymbol__special_new_002F3AA0;
extern "C" void hModule__findModuleValue(void*,int*,int*);
extern "C" void* adhoc__readWordAt0x2C(void*);
extern "C" void func_00305F80(void*,int*,int*);
extern "C" void func_002F3478(void* self,int* a,int* b){hModule__findModuleValue(self,a,b);if(*a)return;if(*b==HSymbol__special_new_002F3AA0)return;void* p=adhoc__readWordAt0x2C(self);if(p){func_002F3478(p,a,b);func_00305F80(self,b,a);}}
