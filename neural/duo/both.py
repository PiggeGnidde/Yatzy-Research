from pathlib import Path as P
s=P('fit45.cpp').read_text().replace('[46]','[56]').replace('obs.a+46','obs.a+56').replace('u<420?0:u-419','u<420?1+5*(u/210)+accumulate(a[u%210].begin(),a[u%210].end(),0):u-409').replace('a[u%210]', '::a[u%210]').replace('i<46','i<56').replace('k<46','k<56').replace('j<=45','j<=55')
P('fit55.cpp').write_text(s)
s=P('counts.h').read_text().replace('b[45]', 'b[55]').replace('return u>>44&1?','int idx=5*(u>>39&1);for(int i=0;i<6;i++)idx+=(u>>(21+3*i))&7;return u>>44&1?').replace('write.value(u)+b[','write.value(u)+b[10+(').replace('+30]:keep.value(u);','+30)]:keep.value(u)+b[idx];')
P('both.h').write_text(s)
for n in ['teval','texact','tverify','diagnose']:
 P(n+'55.cpp').write_text(P(n+'.cpp').read_text().replace('duo.h','both.h'))
s=P('countmap.py').read_text().replace(' table=\'reg signed',' kb=bias[:10];bias=bias[10:]\n table=\'reg signed').replace('default:adj=0;endcase end\\n\'\n s=s.replace','default:begin case({rolls==2,n[2:0]})\\n\'+\'\'.join(f"{i+i//5*3}:adj={v};\\n" for i,v in enumerate(kb))+"default:adj=0;endcase end endcase end\\n"\n s=s.replace')
P('bothmap.py').write_text(s)
