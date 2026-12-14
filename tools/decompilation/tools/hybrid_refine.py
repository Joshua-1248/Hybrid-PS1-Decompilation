#!/usr/bin/env python3
"""Bounded parallel historical C search; candidate ranking, never promotion."""
import argparse, concurrent.futures, itertools, json, os, subprocess, sys, tempfile, time, shutil
from pathlib import Path
import hybrid_match as m
import historical_psx_adapter as h
ROOT=Path(__file__).resolve().parents[1]
def run(argv, timeout, data=None):
 r=subprocess.run(list(map(str,argv)),input=data,capture_output=True,timeout=timeout)
 if r.returncode: raise RuntimeError(f'{argv[0]}: '+r.stderr.decode(errors='replace')[-2500:])
 return r.stdout

def variants(source,groups,limit):
 n=1
 for g in groups:
  if not g['find'] or not isinstance(g['replace'],list):raise ValueError('invalid edit')
  n*=1+len(g['replace'])
  if n>limit:raise ValueError('trial budget exceeded')
 for choices in itertools.product(*(range(1+len(g['replace'])) for g in groups)):
  s=source
  for g,c in zip(groups,choices):
   if s.count(g['find'])!=1:raise ValueError('ambiguous/conflicting edit '+g['name'])
   if c:s=s.replace(g['find'],g['replace'][c-1],1)
  yield choices,s

def score(d):return (not d['address_correct'],d['aligned_edit_word_count'],abs(d['candidate_bytes']-d['expected_bytes']),d['positional_word_distance'])

def trial(job,c):
 name,choices,source,flags,g=job;d=c['out']/name;d.mkdir();s=d/'candidate.c';s.write_text(source);i=d/'candidate.i';raw=d/'candidate.raw.s';proc=d/'candidate.s';obj=d/'candidate.o';elf=d/'candidate.elf';t=time.monotonic();stage='preprocess';v=dict(id=name,choices=choices,flags=flags,g=g,source_sha256=h.sha(s))
 try:
  run([c['clang'],'--target=mipsel-none-elf','-march=mips1','-mabi=32','-ffreestanding','-std=gnu89','-I',c['include'],'-E','-P',s,'-o',i],c['timeout']);stage='cc1'
  run([*c['runner'],c['cc1'],'-quiet',*flags,i,'-o',raw],c['timeout']);stage='maspsx'
  proc.write_bytes(run([sys.executable,c['mas'],'--force-stdin','--aspsx-version=2.86','-G'+str(g)],c['timeout'],raw.read_bytes()));stage='assemble'
  run([c['clang'],'--target=mipsel-none-elf','-march=mips1','-mabi=32','-mno-abicalls','-fno-pic','-c',proc,'-o',obj],c['timeout']);stage='link'
  run([c['lld'],'-m','elf32ltsmip','--entry='+c['symbol'],'--no-undefined','-T',c['ld'],obj,'-o',elf],c['timeout']);stage='compare'
  diff=m.compare(c['rt'],c['range'],elf,c['symbol']);m.write_json(d/'diff.json',diff)
  v.update(status='compiled',score=score(diff),**{k:diff[k] for k in ('candidate_bytes','expected_bytes','candidate_sha256','expected_sha256','exact_bytes_at_address','aligned_edit_word_count','positional_word_distance')})
 except (OSError,ValueError,RuntimeError,subprocess.TimeoutExpired) as e:v.update(status='failed',stage=stage,error=str(e))
 finally:
  for f in (i,obj,elf):f.unlink(missing_ok=True)
 v['seconds']=round(time.monotonic()-t,3);m.write_json(d/'result.json',v);return v

def main():
 p=argparse.ArgumentParser(description=__doc__)
 for n in ('recipe','baserom','layout','cc1','out'):p.add_argument('--'+n,type=Path,required=True)
 p.add_argument('--jobs',type=int,default=4);p.add_argument('--max-trials',type=int,default=128);p.add_argument('--timeout',type=int,default=30);a=p.parse_args()
 if not 1<=a.jobs<=32 or not 1<=a.max_trials<=10000 or a.timeout<=0:p.error('invalid limits')
 r=json.loads(a.recipe.read_text());base=a.recipe.resolve().parent;src=(base/r['source']).resolve();ld=(base/r['linker']).resolve(strict=True);symbol=h.ident(r['symbol']);rt=m.Retail(a.baserom,a.layout);target=rt.section(r.get('target',symbol));cc=h.authenticate(a.cc1);profiles=r['profiles'];vs=list(variants(src.read_text(),r.get('edits',[]),a.max_trials));total=len(vs)*len(profiles)
 if not 0<total<=a.max_trials:p.error('trial budget exceeded or empty profiles')
 a.out.mkdir(parents=True,exist_ok=True)
 if any(a.out.iterdir()):p.error('output must be empty')
 jobs=[];seen=set()
 for choices,s in vs:
  for profile in profiles:
   flags=profile['flags'];g=profile.get('g',0)
   if not all(isinstance(f,str) and f.startswith('-') for f in flags) or type(g)!=int or not 0<=g<=65535:raise ValueError('invalid compiler profile')
   key=(s,tuple(flags),g)
   if key in seen:continue
   seen.add(key);jobs.append((f'trial_{len(jobs):04d}',choices,s,flags,g))
 t=time.monotonic()
 with tempfile.TemporaryDirectory() as tmp:pre=h.probe(cc,tmp)
 if not pre['passed']:raise RuntimeError('historical compiler preflight failed; no fallback')
 c=dict(out=a.out.resolve(),clang=os.environ.get('CLANG','clang'),lld=os.environ.get('LD_LLD','ld.lld'),mas=Path(os.environ.get('HYBRID_MASPSX',ROOT/'third_party/maspsx/maspsx.py')),cc1=cc,runner=pre['runner'],rt=rt,range=target,symbol=symbol,include=src.parent,timeout=a.timeout,ld=ld)
 with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as pool:results=list(pool.map(lambda j:trial(j,c),jobs))
 ranked=sorted((x for x in results if x['status']=='compiled'),key=lambda x:(x['score'],x['id']));exact=[x for x in ranked if x['exact_bytes_at_address']];repeat=None
 if exact:
  j=next(j for j in jobs if j[0]==exact[0]['id']);repeat=trial(('repeat_exact',*j[1:]),c)
 summary=dict(target=target['name'],compiler_sha256=h.CC1_SHA,layout_sha256=rt.layout_sha256,recipe_sha256=h.sha(a.recipe),linker_sha256=h.sha(ld),requested_trials=total,unique_trials=len(jobs),compiled=len(ranked),failed=len(results)-len(ranked),distinct_outputs=len(set(x['candidate_sha256'] for x in ranked)),exact_trials=len(exact),exact_repeat=repeat,elapsed_seconds=round(time.monotonic()-t,3),baseline=results[0],best=ranked[0] if ranked else None,ranked=ranked,failures=[x for x in results if x['status']=='failed'],scope='Candidate search only; no automatic promotion.')
 if ranked:shutil.copyfile(a.out/ranked[0]['id']/'candidate.c',a.out/'best.c')
 m.write_json(a.out/'summary.json',summary);print(json.dumps({k:v for k,v in summary.items() if k not in ('ranked','failures')},indent=2));return 0 if ranked and (not exact or repeat.get('exact_bytes_at_address')) else 1
if __name__=='__main__':raise SystemExit(main())
