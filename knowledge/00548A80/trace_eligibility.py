"""Own-child local eligibility diagnostic. Control observes; exclude changes only reg_qty[r107].
Never use diagnostic output as an accepted source match. Compiler file stays unchanged.
Usage: trace_eligibility.py INPUT.ii OUTPUT.s EVENTS.json nsa control|exclude
"""
import os,sys,ctypes,signal,subprocess,bisect,json,struct
from pathlib import Path
sys.path.insert(0, str(Path.cwd() / 'tools'))
import project
compiler_dir = Path(project.CONFIG['compiler']['dir']).expanduser()
binary = str(compiler_dir / 'lib/gcc-lib/ee/2.96-ee-001003-1/cc1plus')
import hashlib
assert hashlib.sha256(Path(binary).read_bytes()).hexdigest() == '560e6f276134d109e2b4c05ee9c72d4f9215ffc86d784eb4491a3dadf316bf9a'
diag_mode=sys.argv[5] if len(sys.argv)>5 else 'control'
assert diag_mode in ['control','exclude']
lib=ctypes.CDLL(None,use_errno=True);lib.ptrace.restype=ctypes.c_long
names={};syms=[]
for line in subprocess.check_output(['nm','-n',binary],text=True).splitlines():
 a=line.split()
 if len(a)==3:
  address=int(a[0],16);names[a[2]]=address
  if a[1].lower()=='t':syms.append((address,a[2]))
keys=[a for a,b in syms]
def symbol(addr):
 i=bisect.bisect_right(keys,addr)-1
 return (syms[i][1]+'+'+hex(addr-syms[i][0])) if i>=0 else hex(addr)
class Regs(ctypes.Structure):
 _fields_=[(n,ctypes.c_ulonglong) for n in 'r15 r14 r13 r12 rbp rbx r11 r10 r9 r8 rax rcx rdx rsi rdi orig_rax rip cs eflags rsp ss fs_base gs_base ds es fs gs'.split()]
pid=os.fork()
if pid==0:
 lib.ptrace(0,0,None,None)
 os.execv(binary,[binary,'-lang-c++','-quiet','-O2','-G0','-fno-exceptions',*(['-fno-strict-aliasing'] if len(sys.argv)<5 or not sys.argv[4].startswith('strict') else []),*(['-fno-optimize-sibling-calls'] if len(sys.argv)>4 and 'nosib' in sys.argv[4] else []),sys.argv[1],'-o',sys.argv[2]])
def ptrace(op,addr=0,data=0):
 ctypes.set_errno(0);v=lib.ptrace(op,pid,ctypes.c_void_p(addr),ctypes.c_void_p(data))
 err=ctypes.get_errno()
 if v==-1 and err:raise OSError(err,os.strerror(err))
 return v
def read(addr,n):
 return b''.join((ptrace(2,a)&((1<<64)-1)).to_bytes(8,'little') for a in range(addr,addr+n,8))[:n]
def u32(addr):return int.from_bytes(read(addr,4),'little')
def cstr(addr):
 s=b''
 for i in range(128):
  b=read(addr+i,1)
  if b==b'\0':break
  s+=b
 return s.decode(errors='replace')
def rtx(addr,depth=0):
 if not addr:return None
 if depth>3:return hex(addr)
 try:
  code=int.from_bytes(read(addr,2),'little');name=cstr(u32(names['rtx_name']+4*code))
  if name=='mem':return ['mem',rtx(u32(addr+4),depth+1)]
  if name=='plus':return ['plus',rtx(u32(addr+4),depth+1),rtx(u32(addr+12),depth+1)]
  if name=='reg':return ['reg',u32(addr+4)]
  if name=='const_int':return ['const_int',int.from_bytes(read(addr+4,8),'little',signed=True)]
  return [name,hex(addr)]
 except OSError:return ['unreadable',hex(addr)]
def backtrace(regs):
 result=[];fp=regs.rbp&0xffffffff
 for i in range(12):
  try:
   ret=u32(fp+4);nxt=u32(fp)
   result.append(symbol(ret))
   if nxt<=fp or nxt-fp>100000:break
   fp=nxt
  except OSError:break
 return result
def slots():
 result=[];fun=u32(names['cfun'])
 if not fun:return result
 addr=u32(fun+0x120)
 for i in range(64):
  if not addr:break
  result.append({'slot':rtx(u32(addr+4)), 'size':u32(addr+16),'full_size':u32(addr+56),'base_offset':int.from_bytes(read(addr+48,8),'little',signed=True), 'alias_set':int.from_bytes(read(addr+24,8),'little',signed=True),'align':u32(addr+12), 'in_use':read(addr+36,1)[0], 'addr_taken':read(addr+37,1)[0], 'level':u32(addr+40), 'keep':u32(addr+44), 'rtl_expr':hex(u32(addr+32))})
  addr=u32(addr)
 return result
breaks={};pending={};events=[];serial=0

def install(addr):
 old=ptrace(2,addr)&((1<<64)-1)
 if addr not in breaks:breaks[addr]=old&255
 ptrace(5,addr,(old&~255)|0xcc)
def restore(addr):
 old=ptrace(2,addr)&((1<<64)-1);ptrace(5,addr,(old&~255)|breaks[addr])
def active(addr):return addr in entries or bool(pending.get(addr))
os.waitpid(pid,0)
# Hash-verified Sony local_alloc+0x105 is after the complete eligibility loop.
entries={names['find_free_reg']:'find_free_reg', names['local_alloc']+0x105:'eligibility_complete', names['global_alloc']:'global_alloc'}
for addr in entries:install(addr)
child_live=True
compiler_exit=None
try:
 while True:
  ptrace(7)
  _,status=os.waitpid(pid,0)
  if os.WIFEXITED(status):
   child_live=False;compiler_exit=os.WEXITSTATUS(status);print('compiler exit',compiler_exit,file=sys.stderr);break
  if os.WIFSIGNALED(status):
   child_live=False;raise RuntimeError('child signal '+str(os.WTERMSIG(status)))
  sig=os.WSTOPSIG(status)
  if sig!=signal.SIGTRAP:raise RuntimeError('unexpected stop '+str(sig))
  regs=Regs();lib.ptrace(12,pid,None,ctypes.byref(regs));addr=regs.rip-1
  if addr not in breaks:raise RuntimeError('unknown breakpoint '+hex(addr))
  if pending.get(addr):
   e=pending[addr].pop();e['result']=ctypes.c_int(regs.rax&0xffffffff).value;e['return_pointer']=hex(regs.rax&0xffffffff);e['slots_after']=slots()
   if e['name']=='global_alloc':
    renumber=u32(names['reg_renumber']);e['final_registers']={str(rn):int.from_bytes(read(renumber+2*rn,2),'little',signed=True) for rn in range(84,248)}
  if addr in entries:
   serial+=1;name=entries[addr];sp=regs.rsp&0xffffffff;args=[u32(sp+4+i*4) for i in range(7)]
   fun=u32(names['cfun']);level=u32(fun+0x124) if fun else None
   e={'level':level,'id':serial,'name':name,'args':args,'line':u32(names['lineno']),'caller':symbol(u32(sp)),'backtrace':backtrace(regs),'slots_before':slots()};events.append(e)
   if name=='global_alloc':
    ret=u32(sp);pending.setdefault(ret,[]).append(e);install(ret)
   if name=='eligibility_complete':
    assert breaks[addr] == 0x89 and read(addr+1,1) == bytes.fromhex('3d')
    table=u32(names['reg_n_info']); qbase=u32(names['reg_qty'])
    e['diagnostic_mode']=diag_mode;e['reg_qty_base']=hex(qbase);e['reg_info_table']=hex(table)
    e['registers']={}
    for rn in [86,107,108,109]:
     ip=u32(table+16+4*rn)
     words=[ctypes.c_int(u32(ip+4*i)).value for i in range(9)]
     qaddr=qbase+4*rn
     e['registers'][str(rn)]={'info_pointer':hex(ip),'raw_info':words,'reg_qty':ctypes.c_int(u32(qaddr)).value}
    # Match known refs/sets/deaths/block from017's ordinary RTL and neighbouring records.
    cap=e['registers']['107']; pointer=e['registers']['108']; value=e['registers']['109']
    assert cap['reg_qty']==pointer['reg_qty']==value['reg_qty']==-2, e
    assert cap['raw_info'][0]==150 and cap['raw_info'][3]==1 and cap['raw_info'][4]==2 and cap['raw_info'][5]==1 and cap['raw_info'][8]==6, e
    assert pointer['raw_info'][0]==163 and pointer['raw_info'][4]==3 and pointer['raw_info'][5]==1 and pointer['raw_info'][8]==6, e
    assert value['raw_info'][0]==165 and value['raw_info'][4]==5 and value['raw_info'][5]==1 and value['raw_info'][8]==6, e
    e['changed_fields']=[]
    if diag_mode=='exclude':
     qaddr=qbase+4*107;old=ptrace(2,qaddr)&((1<<64)-1)
     ptrace(5,qaddr,(old&0xffffffff00000000)|0xffffffff)
     assert ctypes.c_int(u32(qaddr)).value==-1 and ctypes.c_int(u32(qaddr+4)).value==pointer['reg_qty']
     e['changed_fields']=[{'table':'reg_qty','regno':107,'before':-2,'after':-1}]
   if name=='find_free_reg':
    ptr=u32(names['qty'])+40*args[2];raw=[u32(ptr+4*i) for i in range(9)];e['quantity']={'refs':raw[0],'birth':raw[1],'death':raw[2],'size':raw[3],'calls':raw[4],'first_reg':raw[5],'min_class':raw[6],'alternate_class':raw[7],'mode':raw[8]}
    live=u32(names['regs_live_at']);e['gpr_live']=[(i,hex(u32(live+16*i))) for i in range(args[5],args[6])]
    mask=u32(names['call_fixed_reg_set' if args[3] else ('fixed_reg_set' if raw[4]==0 else 'call_used_reg_set')])
    for i in range(args[5],args[6]):mask|=u32(live+16*i)
    mask|=(~u32(names['reg_class_contents']+16*args[0]))&0xffffffff
    e['unavailable_gpr']=hex(mask)
    e['quantity_phys_reg_before']=u32(ptr+36)
    e['suggestions']={}
    for sn in ['qty_phys_num_sugg','qty_phys_num_copy_sugg']:
     e['suggestions'][sn]=int.from_bytes(read(u32(names[sn])+2*args[2],2),'little')
    for sn in ['qty_phys_sugg','qty_phys_copy_sugg']:
     e['suggestions'][sn]=hex(u32(u32(names[sn])+16*args[2]))
    e['gpr_2_3_available']={str(reg):not bool(mask & (1<<reg)) for reg in [2,3]}
    ret=u32(sp);pending.setdefault(ret,[]).append(e);install(ret)
   elif name in ['assign_stack_temp_for_type','assign_stack_local_1','assign_temp']:
    ret=u32(sp);pending.setdefault(ret,[]).append(e);install(ret)
   elif name=='preserve_temp_slots':e['operand']=rtx(args[0])
  restore(addr);regs.rip=addr;lib.ptrace(13,pid,None,ctypes.byref(regs));ptrace(9);os.waitpid(pid,0)
  if active(addr):install(addr)
finally:
 Path(sys.argv[3]).write_text(json.dumps(events,indent=2))
 if child_live:
  try:os.kill(pid,signal.SIGKILL);os.waitpid(pid,0)
  except ProcessLookupError:pass

if compiler_exit:
 raise SystemExit(compiler_exit)
