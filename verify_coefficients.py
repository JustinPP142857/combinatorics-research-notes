"""Exact truncated-polynomial check of both initializations and the stated limits."""
from functools import lru_cache
D, N = 15, 37
zero, one = (0,)*(D+1), (1,)+(0,)*D
def add(a,b): return tuple(x+y for x,y in zip(a,b))
def sub(a,b): return tuple(x-y for x,y in zip(a,b))
def mul(a,b): return tuple(sum(a[j]*b[i-j] for j in range(i+1)) for i in range(D+1))
def shift(a,j): return (0,)*min(j,D+1)+a[:max(0,D+1-j)]
@lru_cache(None)
def G(n,j):
    if j<0 or j>n: return zero
    if not j or j==n: return one
    return add(G(n-1,j-1),shift(G(n-1,j),j))
def inv(f):
    assert f[0]==1
    a=[1]
    for i in range(1,D+1): a.append(-sum(a[i-j]*f[j] for j in range(1,i+1)))
    return tuple(a)
def summands(n):
    total=zero
    for j in range(n+1):
        g=G(n,j)
        total=add(total,mul(mul(g,g),g))
    return total
def run():
    P=one
    for j in range(1,D+1): P=mul(P,sub(one,shift(one,j)))
    lhs=list(map(summands,range(N+1)))
    checks=0
    for k in (0,1,2,4,8,15,19):
        weights=[one]
        for j in range(1,N+1): weights.append(add(weights[-1],shift(weights[-1],k+j)))
        target=inv(mul(mul(P,P),weights[-1]))
        for force_zero in (False,True):
            W=[]
            for n in range(N+1):
                t=lhs[n]
                for j in range(1,n+1): t=sub(t,mul(mul(G(n,j),weights[j]),W[n-j]))
                W.append(zero if n==1 and force_zero else t)
                for d in range(D+1):
                    if n>=max(2*d+1,d+3):
                        assert W[n][d]==target[d],(k,force_zero,n,d,W[n][d],target[d])
                        checks+=1
                    if k>=d and n>=max(2*d+1,d+3):
                        assert W[n][d]==inv(mul(P,P))[d]
    print('Passed', checks,'fixed-k coefficient comparisons for k = 0,1,2,4,8,15,19; n <=',N,'d <=',D)
    print('Joint limit through q^15:',inv(mul(P,P)))
if __name__=='__main__': run()
