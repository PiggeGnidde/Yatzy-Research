from pathlib import Path
s=Path('search.h').read_text().replace('constexpr L scale=7776LL*7776;','''constexpr L scale=7776LL*7776;
int W;L quant(L t){return clamp(t+32768,0LL,65535LL)>>(16-W);}''').replace('L t=v[ids[j][i]]+scale*512*score[i][j];','L t=scale*quant(v[ids[j][i]]/scale+512*score[i][j]);').replace('?b[j]:scale*p.value(bits(m,r,210*k+j))','?(b[j]/scale)*scale:scale*quant(p.value(bits(m,r,210*k+j)))')
Path('quant.h').write_text(s)
Path('qexact.cpp').write_text(Path('exact.cpp').read_text().replace('search.h','quant.h').replace('prepare();','prepare();W=atoi(getenv("WIDTH"));'))
