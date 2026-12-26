"""Exact-arithmetic checks: brute-force dense sets for a<=8, planted-target
control, and the M-bound derivation numerically."""
from fractions import Fraction
from itertools import combinations
import math
# brute force: all subsets of [2..40] with gaps<=2 containing a, a<=8, sum==1?
def dense_sets(a,M):
    # generate by recursion on next denominator
    out=[]
    def rec(prev,cur,s):
        if s==1 and len(cur)>=2: out.append(tuple(cur))
        if s>1: return
        for gap in (1,2):
            n=prev+gap
            if n<=M: rec(n,cur+[n],s+Fraction(1,n))
    rec(a,[a],Fraction(1,a))
    return out
for a in range(2,9):
    M=math.ceil(math.e**2*(a+1))
    sols=dense_sets(a,M)
    print(f"exact brute a={a} M={M} solutions={sols}")
    assert not sols
# planted control: dense set with known sum must be found by same generator
target_set=[9,10,12,14,15,17,19,20]
t=sum(Fraction(1,x) for x in target_set)
found=[]
def rec2(prev,cur,s):
    if s==t and len(cur)>=2: found.append(tuple(cur))
    if s>t: return
    for gap in (1,2):
        n=prev+gap
        if n<=25: rec2(n,cur+[n],s+Fraction(1,n))
rec2(9,[9],Fraction(1,9))
assert tuple(target_set) in found
print("planted-target control found:",target_set,"sum",t)
# negative control: {2,3,6} sums to 1 but has gap 3, must not appear as dense
assert (2,3,6) not in dense_sets(2,math.ceil(math.e**2*3))
print("negative control {2,3,6} correctly excluded (gap 3)")
# bound check: sum_{j<J} 1/(a+2j+1) >= (1/2) ln((a+2J+1)/(a+1))
for a in range(2,30):
    for J in range(1,60):
        lhs=sum(1.0/(a+2*j+1) for j in range(J))
        rhs=0.5*math.log((a+2*J+1)/(a+1))
        assert lhs>=rhs-1e-12
print("pair-block integral bound verified numerically a=2..29")
print("ALL CHECKS PASS")
