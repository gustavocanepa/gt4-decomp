/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Iter { void *node; char pad[12]; };
struct Tree { int allocator; void *header; Iter find(void *) __asm__("func_005F1CA0"); };
extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);
extern "C" int func_00326F68(void *self,void *key) {
 acquireLock(self);
 Tree *t = (Tree *)((char *)self+0x30);
 Iter it = t->find(key);
 Iter end;
 end.node = t->header;
 int found = it.node != end.node;
 releaseLock(self);
 return found;
}
