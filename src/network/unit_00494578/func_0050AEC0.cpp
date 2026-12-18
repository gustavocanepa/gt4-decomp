struct Arg { int value; int status; };
extern "C" {
int network__readWordFromGlobal0x64A344();
int network__readWordFromGlobal0x64A348();
void func_0050E828();
extern int D_0064A30C;
extern short D_0064A310;
void func_0050AEC0(Arg *p) {
 int status = p->status;
 if (status == 1) {
  D_0064A30C = p->value;
  if (D_0064A310 == status) func_0050E828();
 } else { D_0064A30C = p->value; }
 if (network__readWordFromGlobal0x64A344()) {
  int v = network__readWordFromGlobal0x64A348();
  ((void (*)(int,int))network__readWordFromGlobal0x64A344())(D_0064A30C,v);
 }
}
}
