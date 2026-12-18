extern char D_00617AB0[], D_00617BB0[], D_00617AA8[], D_0068BB98[], D_0068BBA8[];
extern const int D_0068BB24;
extern "C" void network__destroyAndDeleteIfOwned_004ACAB0(void *,int);
extern "C" void func_004ACC28(void *,int,int,void *,void *,int);
static inline bool is_mode0(int mode) { return mode==0; }
extern "C" void unitStatics_00100D10__dispatch(int initialize,int priority) {
 if(priority==0xffff && initialize==1) func_004ACC28(D_00617AB0,0,D_0068BB24,D_0068BB98,0,1);
 if(priority==0xffff && initialize==1) func_004ACC28(D_00617BB0,1,D_0068BB24,D_0068BBA8,D_00617AA8,0);
 if(priority==0xffff && is_mode0(initialize)) network__destroyAndDeleteIfOwned_004ACAB0(D_00617BB0,2);
 if(priority==0xffff && initialize==0) network__destroyAndDeleteIfOwned_004ACAB0(D_00617AB0,2);
}
