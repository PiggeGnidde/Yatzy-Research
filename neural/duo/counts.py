from pathlib import Path as P
s=P('wide.cpp').read_text().replace('obs.a+16','obs.a+46').replace('[16]','[46]').replace('u<420?0:u<456?1+(u-420)/6:u-449','u<420?0:u-419').replace('i<16','i<46').replace('k<16','k<46').replace('j<=15','j<=45').replace('step*n/256','step*n/1024').replace('pass<4','pass<6')
P('fit45.cpp').write_text(s)
s=P('duo.h').read_text().replace('b[15]', 'b[45]').replace('b[u>>40&15]','b[(u>>40&15)<6?(u>>40&15)*6+(u>>45):(u>>40&15)+30]')
P('counts.h').write_text(s)
for n in ['teval','texact','tverify']:
 P(n+'45.cpp').write_text(P(n+'.cpp').read_text().replace('duo.h','counts.h'))
s=P('final.py').read_text().replace('51*512','54*512')
i=s.index(' table=');j=s.index(' s=s.replace',i)
s=s[:i]+''' table='reg signed [12:0] adj;always @* begin case(action)\\n'
 for r in range(6):
  table+=f'{32+r}:begin case(u[{r+1}])\\n'+''.join(f'{c}:adj={bias[r*6+c]};\\n' for c in range(6))+'default:adj=0;endcase end\\n'
 table+=''.join(f'{38+j}:adj={v};\\n' for j,v in enumerate(bias[36:]))+'default:adj=0;endcase end\\n'
''' +s[j:]
P('countmap.py').write_text(s)
