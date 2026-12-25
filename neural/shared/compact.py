import sys,subprocess,re
w=int(sys.argv[1])
s=subprocess.check_output([sys.executable,'shared.py','8','5','1'],text=True)
s=s.replace('W=11,','W='+str(w)+',').replace('sum[14:5]',f'sum[14:{16-w}]').replace('rolls==2?8:16',f'rolls==2?{8>>(11-w)}:{16>>(11-w)}')
s=re.sub(r'^(2[4-9]|3[0-7]):tweak=.*\n','',s,flags=re.M)
s=re.sub(r'^(3[89]|4[0-9]):tweak=',lambda m:str(int(m[1])-14)+':tweak=',s,flags=re.M).replace('if(j==49)','if(j==35)')
print(s)
