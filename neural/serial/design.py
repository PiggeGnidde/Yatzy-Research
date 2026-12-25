from core import core
from make import chip
import sys
def design(w1,w2,mode,serial,enc,prog,code):
 s=chip(prog,5,2)
 s=s[:s.index('module net(')]+core(code,w1,w2,mode,serial)+s[s.index('module control('):]
 if enc:
  from squeeze import squeeze
  s=squeeze(s,enc)
  if enc&32:
   from scan import scan
   s=scan(s)
 if enc&64:
  from cache import cache
  assert not serial
  s=cache(s)
 if enc&128:
  from digit import digit
  s=digit(s)
 if enc&256:
  from bias import bias
  s=bias(s)
 if enc&512:
  from refine import refine
  s=refine(s)
 if enc&1024:
  from bias import multi
  s=multi(s)
 return s
if __name__=='__main__':print(design(*map(int,sys.argv[1:6]),*sys.argv[6:]))
