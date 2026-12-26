// Second implementation: recursion over chosen denominators (next term is
// prev+1 or prev+2), remainder tracked explicitly, tail bound = sum of
// reciprocals of ALL integers from prev+1 to M (an overestimate of any
// dense tail). Same M bound as dense287.c. No p-adic forcing.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
static int A,M; static long double suf[10000];
static long long nodes=0; static int chosen[10000],nch=0;
static long double closest=1e100L;
static void dfs(int prev,long double cur){
  nodes++;
  long double d=fabsl(cur-1.0L); if(d<closest && nch>=2)closest=d;
  if(d<1e-12L && nch>=2){printf("CANDIDATE a=%d:",A);for(int i=0;i<nch;i++)printf(" %d",chosen[i]);printf("\n");}
  if(cur>1.0L+1e-9L) return;
  if(prev>=M) return;
  if(cur+suf[prev+1] < 1.0L-1e-9L) return;
  for(int gap=1;gap<=2;gap++){
    int n=prev+gap; if(n>M)break;
    chosen[nch++]=n; dfs(n,cur+1.0L/n); nch--;
  }
}
int main(int argc,char**argv){
  A=atoi(argv[1]); M=(int)ceill(exp(2.0L)*(A+1));
  suf[M+2]=0; for(int i=M;i>=1;i--)suf[i]=suf[i+1]+1.0L/i;
  chosen[nch++]=A; dfs(A,1.0L/A);
  printf("ALT a=%d M=%d nodes=%lld closest=%.3Le\n",A,M,nodes,closest);
  return 0;
}
