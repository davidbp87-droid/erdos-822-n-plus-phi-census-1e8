// Segmented factorization census: values n+phi(n), n+sigma(n), n+tau(n), n+omega(n) <= N
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
int main(int argc,char**argv){
 long N=atol(argv[1]); long B=1<<20;
 int lim=100000; char *comp=calloc(lim+1,1); int primes[10000],np=0;
 for(int i=2;i<=lim;i++){if(!comp[i])primes[np++]=i; if((long)i*i<=lim)for(long j=1L*i*i;j<=lim;j+=i)comp[j]=1;}
 // bitmaps 4 x (N+1 bits)
 size_t bytes=(N+8)/8; unsigned char *bm[4]; for(int k=0;k<4;k++)bm[k]=calloc(bytes,1);
 uint32_t *rem=malloc(B*4),*phi=malloc(B*4),*sig=malloc(B*4); uint16_t *tau=malloc(B*2); unsigned char *om=malloc(B);
 for(long lo=1;lo<=N;lo+=B){ long hi=lo+B-1; if(hi>N)hi=N; long m=hi-lo+1;
  for(long i=0;i<m;i++){rem[i]=lo+i;phi[i]=lo+i;sig[i]=1;tau[i]=1;om[i]=0;}
  for(int pi=0;pi<np;pi++){long p=primes[pi]; if(p*p>hi && p>hi)break; if(p>hi)break;
   long start=((lo+p-1)/p)*p;
   for(long j=start;j<=hi;j+=p){ long i=j-lo; if(rem[i]%p)continue; int e=0; long pw=1,sum=1;
     while(rem[i]%p==0){rem[i]/=p;e++;pw*=p;sum+=pw;}
     phi[i]=phi[i]/p*(p-1); sig[i]*=sum; tau[i]*=(e+1); om[i]++;
   }
   if(p*p>hi) { /* larger primes: only possible as rem prime, handled below; but primes between sqrt and hi dividing numbers: rem captures */ }
  }
  for(long i=0;i<m;i++){ long n=lo+i;
   if(n==1){phi[i]=1;sig[i]=1;tau[i]=1;om[i]=0;}
   else if(rem[i]>1){ long p=rem[i]; phi[i]=phi[i]/p*(p-1); sig[i]*=(p+1); tau[i]*=2; om[i]++; }
   long v[4]={n+phi[i],n+sig[i],n+tau[i],n+om[i]};
   for(int k=0;k<4;k++) if(v[k]<=N) bm[k][v[k]>>3]|=1<<(v[k]&7);
  }
 }
 const char*names[4]={"phi","sigma","tau","omega"};
 for(int k=0;k<4;k++){ long cnt=0; long checkpoints[8]={1000,10000,100000,1000000,10000000,100000000,1000000000L,0};
   printf("%s",names[k]);
   long ci=0; long gap=0,maxgap=0,gapend=0;
   for(long v=1;v<=N;v++){ if(bm[k][v>>3]>>(v&7)&1){cnt++; if(gap>maxgap){maxgap=gap;gapend=v;} gap=0;} else gap++;
     if(checkpoints[ci]==v){printf(" %ld:%ld(%.6f)",v,cnt,(double)cnt/v);ci++;} }
   printf(" total=%ld density=%.8f maxgap=%ld ending=%ld\n",cnt,(double)cnt/N,maxgap,gapend);
 }
 return 0;
}
