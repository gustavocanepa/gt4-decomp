/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void RefCounter__retain(void*),RefCounter__release(void*);
struct Ref { void* p; Ref() asm("func_00291150"); Ref(const Ref&) asm("func_00291030"); ~Ref() asm("func_00291048"); Ref& operator=(const Ref& o) {if(this!=&o){void* q=o.p;if(q)RefCounter__retain(q);if(p)RefCounter__release(p);p=q;}return *this;} };
struct Str {char* p;};
struct Entry {short adjustment;short unused;Ref(*call)(void*,Str*,int,int);};
struct Service {int unknown;Entry* table;};
struct Obj {char unknown[16];Service* service;};
extern "C" int mRootWindow__getDataCache(Obj*,Ref*,Str*) throw();
extern "C" void func_0026A698(Obj*,Str*,Ref*) throw();
extern "C" Ref func_0026AAD8(Obj* self,Str* key,int cached,int a,int b) {
 Ref result;
 if(cached && mRootWindow__getDataCache(self,&result,key))return result;
 Service* service=self->service;
 Entry* e=(Entry*)((char*)service->table+0x238);
 result=e->call((char*)service+e->adjustment,key,a,b);
 if(cached)func_0026A698(self,key,&result);
 return result;
}
