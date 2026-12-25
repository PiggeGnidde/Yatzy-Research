import sys,subprocess
s=subprocess.check_output([sys.executable,'bounded.py','0'],text=True)
assert 'rolls==2?0:16;' in s
print(s.replace('rolls==2?0:16;','rolls==2?0:8;'))
