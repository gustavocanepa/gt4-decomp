/* compiler: ee-gcc2.96-g */
struct Pair { double value; } __attribute__((packed));
struct Blob { double value; } __attribute__((packed));
enum EntryState { ES0 };
struct Entry { struct Pair time; int stamp; enum EntryState state; int f10; int f14; char p18[8]; int f20; };
struct Self;
enum NodeState { NS0 };
struct Msg { struct Self *self; int state; int result; int code; void *arg; };
struct Self {
 char p0[0x100]; struct Entry *entry; unsigned int index; char p108[0x1c]; void (*callback)(struct Msg *); void *arg;
 char p12c[0x18]; enum NodeState state; char p148[4]; int retries; int count; char p154[4]; int kind;
 char p15c[4]; int id;
};
struct Mgr { char p0[8]; void (*stop)(struct Self *); int (*start)(struct Self *, int); char p10[8]; int (*active)(); };
struct Ops { char pad[0x74]; int (*later)(double, double); };
struct Log { char pad[0x4c]; void (*print)(int, const char *); };
struct Clock { char pad[0x6c]; int now; };
extern struct Mgr *D_0064B4AC;
extern struct Ops *D_0064B4B0;
extern struct Log *D_0064B4A8;
extern struct Clock *D_0064B47C;
extern char D_0086869C[];
extern int func_00531040(struct Pair *);
extern int func_00530F98(struct Blob *);
extern int func_00535CB0(struct Self *, unsigned, struct Entry **);
enum Result { R0 };
extern int func_005330A8(enum Result *, unsigned);
extern void func_00534990(struct Self *, int, int);
extern void *func_005A48D8(void *, int, unsigned);
void func_00533318(struct Self *self, int start, int index, int retries, unsigned code) {
 struct Blob last;
 struct Pair now;
 struct Msg m;
 struct Entry *e;
 enum Result result = 0;
 int reason;
 int kind;
 int stamp;
 if (start) {
  if (self == 0 || index >= self->count) goto fail;
  e = 0;
  func_00535CB0(self, index, &e);
  if (!e) return;
  if (D_0064B4AC && D_0064B4AC->active(self, e) && retries == 1 && D_0064B4AC->start(self, index)) return;
  self->entry = e;
  self->index = index;
  self->retries = retries - 1;
  e->state = 2;
  result = 0;
  reason = 0;
  e->f10 = 0;
  self->state = 1;
  e->f14 = 0;
  {
   func_00531040(&now);
   func_00530F98(&last);
   if (D_0064B4B0->later(now.value, last.value))
    D_0064B4A8->print(self->id, D_0086869C);
  }
  func_00531040(&e->time);
  stamp = D_0064B47C->now;
  kind = self->kind;
  e->stamp = stamp;
  e->f20 = 1;
  if (kind == 4) func_00534990(self, 1, 4);
  goto done;
 fail:
  if (D_0064B4AC && D_0064B4AC->active(self)) D_0064B4AC->stop(self);
  if (self) { self->state = 3; self->index = 0x100; self->entry = 0; }
  result = 1;
  reason = index >= self->count ? 0x1c : 3;
 } else {
  if (D_0064B4AC && D_0064B4AC->active(self)) D_0064B4AC->stop(self);
  if (self) self->state = 3;
  reason = 3;
  if (func_005330A8(&result, code)) result = 1;
 }
done:
 if (self->callback) {
  func_005A48D8(&m, 0, sizeof m);
  m.self = self;
  if (self) m.state = self->state; else m.state = 3;
  m.result = result;
  m.code = reason;
  m.arg = self->arg;
  self->callback(&m);
  self->callback = 0;
  self->arg = 0;
 }
}
