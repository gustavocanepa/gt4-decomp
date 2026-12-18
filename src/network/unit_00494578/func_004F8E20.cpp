extern "C" void acquireLock(void*);
extern "C" void releaseLock(void*);
extern "C" void func_005A6AB0(char*,const char*,int);
extern "C" void func_004F8E20(char* self,int a,int b,int c,const char* text){acquireLock(self+8);*(int*)(self+8528)=a;*(int*)(self+8532)=a;*(int*)(self+8536)=b;*(int*)(self+8540)=c;if(text)func_005A6AB0(self+8544,text,32);else self[8544]=0;releaseLock(self+8);}
