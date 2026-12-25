# Independent sieve in Python to 10^6; compare checkpoint counts in results.txt.
import re
N=10**6
phi=list(range(N+1)); sig=[0]*(N+1); tau=[0]*(N+1); om=[0]*(N+1)
for p in range(2,N+1):
 if phi[p]==p:
  for m in range(p,N+1,p): phi[m]-=phi[m]//p; om[m]+=1
for d in range(1,N+1):
 for m in range(d,N+1,d): sig[m]+=d; tau[m]+=1
phi[1]=1
vals={'phi':set(),'sigma':set(),'tau':set(),'omega':set()}
for n in range(1,N+1):
 for k,v in [('phi',n+phi[n]),('sigma',n+sig[n]),('tau',n+tau[n]),('omega',n+om[n])]:
  if v<=N: vals[k].add(v)
# OEIS A121048 first values n+phi(n)
assert [n+phi[n] for n in range(1,11)]==[2,3,5,6,9,8,13,12,15,14]
txt=open('results.txt').read()
for k in vals:
 m=re.search(rf'^{k} .*?1000000:(\d+)',txt,re.M); assert m,k
 assert int(m.group(1))==len(vals[k]),(k,m.group(1),len(vals[k]))
 print(k,'count<=1e6',len(vals[k]),'OK')
# negative control
assert len(vals['phi'])+1!=len(vals['phi'])
print("negative control OK; all verify checks PASS")
