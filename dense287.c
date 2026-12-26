// Exhaustive search: sets a=n1<...<nk, gaps <=2, sum 1/ni = 1.
// Bound: aligned pair blocks [a+2j,a+2j+1] each contain a term, so
// 1 >= sum_j 1/(a+2j+1) >= (1/2) ln((a+2J+1)/(a+1)), giving M <= e^2 (a+1).
// We use M = ceil(e^2 (a+1)) (conservative). Long-double sums; pruning
// margins 1e-9 are >> accumulated rounding error (<1e-15), and any leaf
// within 1e-9 of 1 would be printed as CANDIDATE for exact checking.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
static int A,M; static long double suf[10000];
static long long nodes=0; static int chosen[10000],nch=0,forced_out[10000];
static long double closest=1e100L;
static int is_prime_power(int q){int p=0;for(int d=2;d<=q;d++)if(q%d==0){p=d;break;}int t=q;while(t%p==0)t/=p;return t==1;}
static void dfs(int n,long double cur,int prev_in){
  nodes++;
  if(cur>1.0L+1e-9L) return;
  if(n>M){
    long double d=fabsl(cur-1.0L); if(d<closest)closest=d;
    if(d<1e-12L){printf("CANDIDATE a=%d:",A);for(int i=0;i<nch;i++)printf(" %d",chosen[i]);printf("\n");}
    return;
  }
  if(cur+suf[n] < 1.0L-1e-9L) return;
  if(n==A){chosen[nch++]=n;dfs(n+1,cur+1.0L/n,1);nch--;return;}
  if(forced_out[n]){ if(prev_in) dfs(n+1,cur,0); return; }
  chosen[nch++]=n; dfs(n+1,cur+1.0L/n,1); nch--;
  if(prev_in) dfs(n+1,cur,0);
}
int main(int argc,char**argv){
  A=atoi(argv[1]); M=(int)ceill(exp(2.0L)*(A+1));
  suf[M+2]=0; for(int i=M;i>=1;i--)suf[i]=suf[i+1]+1.0L/i;
  // p-adic forcing: if a prime power q|n has a unique multiple in [A,M],
  // n cannot lie in an integer-sum set (denominator would retain p).
  for(int n=A;n<=M;n++)for(int q=2;q<=M;q++)if(n%q==0&&is_prime_power(q)){
    int cnt=0; for(int m=A;m<=M;m++)if(m%q==0)cnt++;
    if(cnt==1)forced_out[n]=1;
  }
  dfs(A,0.0L,0);
  printf("a=%d M=%d nodes=%lld closest=%.3Le\n",A,M,nodes,closest);
  return 0;
}
