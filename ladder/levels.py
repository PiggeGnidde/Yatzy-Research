def levels(p='B/4'):
 w={};ls={}
 for k in range(5,101,5):
  new={int(l.split()[0]):l.split(' ',1)[1].strip() for l in open(f'{p}-{k}.w')}
  assert len(new)+2==k and w.items()<=new.items()
  ls[k]=[(j,x) for j,x in new.items() if j not in w];w=new
 return ls
if __name__=='__main__':
 levels('A/6')
 for k,l in levels().items():print(k,*l)
