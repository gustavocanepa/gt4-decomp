struct Node{Node*next,*prev;int value;};struct Iter{Node*p;Iter(){}Iter(Node*n){p=n;}Iter(const Iter&x){p=x.p;}};struct S{char pad[0x1c];Node*head;};
extern "C" void acquireLock(void*),releaseLock(void*);extern "C" void**func_005EC158();extern "C" void*adhoc__allocateAligned(int,int,void*);
inline Iter insert(Iter pos,const int&value){Node*n=(Node*)adhoc__allocateAligned(12,4,*func_005EC158());int*p=&n->value;if(p)*p=value;n->next=pos.p;n->prev=pos.p->prev;pos.p->prev->next=n;pos.p->prev=n;return Iter(n);}
extern "C" void func_002EAB90(S*self,int unused,int value){int copy=value;acquireLock((char*)self+0x44);Iter result=insert(Iter(self->head),copy);releaseLock((char*)self+0x44);}
