"""Lossless archive for 4-bit NAS models plus raw GP instructions.
Uses a single big integer as an asymmetric numeral system state."""
import sys
from pathlib import Path
from bisect import bisect_right
from itertools import accumulate

def length(x):
    assert x[0]&24==24
    f=sum(i.bit_count() for i in x[3:11])
    return (f*x[1]+x[1]*x[2]+x[2]+1)//2

def compress(x):
    k=length(x)
    symbols=x[11:11+k].hex()
    freq=[symbols.count(c) for c in '0123456789abcdef']
    assert max(freq)<256
    cdf=list(accumulate([0]+freq))
    a=1
    for s in reversed(symbols):
        i=int(s,16)
        q,r=divmod(a,freq[i])
        a=q*cdf[-1]+cdf[i]+r
    return x[:11]+bytes(freq)+x[11+k:]+a.to_bytes((a.bit_length()+7)//8,'big')

def expand(y):
    k=length(y)
    cdf=list(accumulate([0]+list(y[11:27])))
    assert cdf[-1]==2*k
    # instruction count is in the additional framing byte
    pos=28+3*y[27]
    a=int.from_bytes(y[pos:],'big')
    digits=[]
    for _ in range(2*k):
        q,r=divmod(a,2*k)
        i=bisect_right(cdf,r)-1
        a=q*(cdf[i+1]-cdf[i])+r-cdf[i]
        digits.append(format(i,'x'))
    assert a==1
    return y[:11]+bytes.fromhex(''.join(digits))+y[28:pos]

def pack(x):
    n=len(x)-11-length(x)
    assert n%3==0
    z=compress(x)
    return z[:27]+bytes([n//3])+z[27:]

if __name__=='__main__':
    for name in sys.argv[1:]:
        x=Path(name).read_bytes()
        z=pack(x)
        assert expand(z)==x
        Path(name+'.ans').write_bytes(z)
        print(name,len(x),len(z))
