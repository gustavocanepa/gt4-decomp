/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Obj { char pad[0x30]; void (*handler)(Obj *); int handlerArg; };
struct Node { Obj *object; Node *prev; Node *next; };
struct List { Node *head; Node *tail; };
struct Pool { char pad[0x10]; char mutex[0x98]; List list; };
extern Pool D_0084B480;
extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);
extern "C" void func_0057CB80(List *, Node *);
extern "C" void func_004AC5D0(Obj *) throw();
extern "C" void network__forwardSecondArgument(Obj *);
static inline Obj *pop(List *list) {
 Obj *result=0;
 Node *node=list->head;
 if(node) {
  func_0057CB80(list,node);
  result=node->object;
 }
 return result;
}
static inline Obj *allocate(Pool *pool) {
 acquireLock(pool->mutex);
 Obj *result=pop(&pool->list);
 releaseLock(pool->mutex);
 return result;
}
extern "C" Obj *func_004AC660() {
 Obj *result=allocate(&D_0084B480);
 if(result) {
  func_004AC5D0(result);
  result->handlerArg=0;
  result->handler=network__forwardSecondArgument;
 }
 return result;
}
