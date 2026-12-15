"""Compare an own-child allocation diagnostic; never return a source MATCH verdict.
Run from repository root with the gt4 virtualenv Python and scratch directory argument.
Generated retail listings stay in ignored build/ only.
"""
from pathlib import Path
import hashlib,json,os,struct,subprocess,sys
r=Path.cwd();p=Path(sys.argv[1]).resolve();sys.path.insert(0,str(r/'tools'));import match,project
assert p.is_relative_to((r/'build').resolve()), 'Generated comparisons belong under ignored build/'
addr=0x00548A80; assembler=Path(project.CONFIG['compiler']['dir']).expanduser()/'bin/ee-as'
base,game=match.load_text();target=match.words_at(base,game,addr,match.function_span(addr))
source=Path(sys.argv[2]) if len(sys.argv)>2 else r/'near_misses/func_00548A80.cpp'
ordinary=match.read_object(str(match.compile_c(str(source))),True)
result={'diagnostic_only':True,'accepted_source_match':False,'compiler_sha256':hashlib.sha256((Path(project.CONFIG['compiler']['dir']).expanduser()/'lib/gcc-lib/ee/2.96-ee-001003-1/cc1plus').read_bytes()).hexdigest()}
final={}
for n in ['control','exclude']:
 subprocess.run([str(assembler),'-G0','-o',str(p/(n+'.o')),str(p/(n+'.s'))],check=True)
 obj=match.read_object(str(p/(n+'.o')),True); code,relocs,funcs=obj;fn,off,size=funcs[0]
 words=list(struct.unpack_from('<%dI'%((len(code)-off)//4),code,off));linked,unresolved=match.link_words(words,relocs,off,addr)
 assert not unresolved and len(linked)==167 and all(w==0 for w in target[len(linked):])
 diffs=[i for i,(a,b) in enumerate(zip(target,linked)) if a!=b]
 result[n]={'text_bytes':len(code),'compared_words':len(linked),'diff_count':len(diffs),'diff_indices':diffs,'unresolved':list(unresolved),'text_sha256':hashlib.sha256(code).hexdigest()}
 if n=='control':
  eq={'text_equal':ordinary[0]==obj[0],'relocations_equal':ordinary[1]==obj[1],'functions_equal':ordinary[2]==obj[2]}
  assert all(eq.values());result['control_equivalence']=eq
 events=json.loads((p/(n+'-events.json')).read_text());compact=[]
 for e in events:
  if e['name']=='eligibility_complete':
   compact.append({k:e[k] for k in ['name','diagnostic_mode','registers','changed_fields']})
   assert e['registers']['107']['raw_info']==[150,187,187,1,2,1,8,0,6]
   assert len(e['changed_fields'])==(n=='exclude')
  elif e['name']=='global_alloc':
   final[n]=e['final_registers'];compact.append({'name':e['name'],'final_registers':e['final_registers']})
  else:compact.append({k:e[k] for k in ['id','quantity','result','unavailable_gpr']})
 (p/(n+'-compact-ledger.json')).write_text(json.dumps(compact,indent=2)+'\n')
 lines=['DIAGNOSTIC ONLY - NEVER AN ACCEPTED SOURCE MATCH']+[f"{'!' if a!=b else ' '} {addr+4*i:08X} {match.disasm(a,addr+4*i):45} | {match.disasm(b,addr+4*i)}" for i,(a,b) in enumerate(zip(target,linked))]
 (p/(n+'-retail-comparison.txt')).write_text('\n'.join(lines)+'\n')
result['changed_final_homes']={k:{'control':v,'exclude':final['exclude'][k]} for k,v in final['control'].items() if final['exclude'][k]!=v}
assert result['control']['diff_count']==5 and result['exclude']['diff_count']==0
assert result['changed_final_homes']=={'108':{'control':2,'exclude':3},'109':{'control':3,'exclude':2}}
(p/'comparison-summary.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result,indent=2))
