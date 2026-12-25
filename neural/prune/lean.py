import subprocess,sys
s=subprocess.check_output([sys.executable,'rom.py',*sys.argv[1:]],text=True)
s=s.replace('if(!inner||val>peak)peak<=val;if(inner)i<=84;else i<=87;', 'i<=87;')
s=s.replace('candidate=inner?acc[W-1:0]:peak;', "candidate=sum< -32768?0:sum>=32768?{W{1'b1}}:{~sum[15],sum[14:5]};")
s=s.replace('reg signed [9:0] h;', 'reg signed [8:0] h;')
print(s)
