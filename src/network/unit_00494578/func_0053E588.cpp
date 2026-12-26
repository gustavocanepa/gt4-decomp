/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Opens a session connection in mode 0x1000 or 0x800 (the twin of func_0053E380, which ends in state 2).
 * Returns 2 for a null self or callback, 0xD6DA if the session is busy and 100 if func_0053EF68 refuses.
 * When the mode's flag (D_0064C11C for 0x1000, D_0064C120 for 0x800) is already set it skips straight to
 * the connected state. Otherwise it builds the request line (func_0053BB70), resolves the host
 * (func_0053B6E8), checks the mode against the allowed mask D_0086B540[0] (0xD6DD if not allowed), clears
 * the mode's counter and opens socket channel 8 or 7 (any other mode returns 2). An open error is
 * returned, and a null handle returns 0. Then it opens the session, formats the address, sends the
 * request and checks the whole line was written; on failure it closes the session and the socket and
 * returns the error. On success the state becomes 3, the timer restarts and the connection records the
 * callback and mode. */
struct Session;
typedef void (*Callback)(Session *, int, int);
struct Conn {
 void *session; int handle; int mode; int pC; char timer[8]; char p18[0x2018];
 int async,zero; char p2038[0xc]; int flag;
 char p2048[0xc]; Callback onOpen; Callback onConnect; char p205C[0x20]; char request[0x800]; char host[0x800];
 void start(Callback cb, int m) { onConnect=cb; mode=m; }
};
extern "C" int func_00540BF8(int *,unsigned int,int);
struct Self { char p[0x3c]; int state; int pad40; Conn *conn; int arg;
 int openSocket(unsigned int channel) {
  Conn *c=conn;
  c->zero=0;
  c->flag=0;
  return func_00540BF8(&c->handle,channel,arg);
 }
};
struct Address { unsigned long value; char pad[8]; };
struct Params { int zero,size,other; };
struct Iface {
 char p[0x14]; int (*open)(Conn *,unsigned long,int,Params *);
 void (*close)(void *);
 int (*write)(void *,char *,int,int *);
 char q[0x4c]; void (*init)(void *);
 char r[8]; void (*format)(char *,unsigned long);
};
extern Iface *D_0064B4B0;
extern int D_0086B540[];
extern char D_006C42F8[];
extern int D_0064C11C;
extern int D_0064C120;
extern int D_0086C848;
extern int D_0086C850;
extern "C" int func_0053BB70(int *,int,char *);
extern "C" int func_0053B6E8(char *,char *,Address *,int *) throw();
extern "C" void func_00540EB0(int);
extern "C" int func_0057F260(const char *) throw();
extern "C" void *func_005A48D8(void *,int,unsigned int);
extern "C" void func_0057DA20(char *,const char *,...);
extern "C" int func_0053EF68(Session *);
extern "C" int func_0053A878(void *) throw();
extern "C" int func_0053E588(Session *session,int mode,Callback cb) {
 Self *self=(Self *)session;
 Params params;
 Address address;
 char text[16];
 int length,written;
 int r;
 if(!self) return 2;
 if(self->state) return 0xd6da;
 if(!cb) return 2;
 if(func_0053EF68(session)) return 100;
 if((mode&0x1000 && !D_0064C11C) || (mode&0x800 && !D_0064C120)) {
  r=func_0053BB70(D_0086B540,mode,self->conn->request);
  if(r) return r;
  r=func_0053B6E8(self->conn->request,self->conn->host,&address,&length);
  if(r) return r;
  if(!(mode & D_0086B540[0])) return 0xd6dd;
  if(mode==0x1000) {
   D_0086C848=0;
   r=self->openSocket(8);
   if(r || !self->conn->handle) return r;
  }
  else if(mode==0x800) {
   D_0086C850=0;
   r=self->openSocket(7);
   if(r || !self->conn->handle) return r;
  }
  else return 2;
  func_005A48D8(&params,0,sizeof(params));
  params.size=0x800;
  params.zero=0;
  r=D_0064B4B0->open(self->conn,address.value,length,&params);
  if(r==0) {
   D_0064B4B0->format(text,address.value);
   func_0057DA20(self->conn->request,D_006C42F8,self->conn->host,text,length);
   r=D_0064B4B0->write(self->conn->session,self->conn->request,func_0057F260(self->conn->request),&written);
   if(r==0 && func_0057F260(self->conn->request)==written) goto success;
   D_0064B4B0->close(self->conn->session);
  }
  func_00540EB0(self->conn->handle);
  return r;
 }
 success:
 Conn *c=self->conn;
 self->state=3;
 func_0053A878(c->timer);
 self->conn->start(cb,mode);
 return 0;
}
