from pathlib import Path
s=Path('ceiling.cpp').read_text().replace('opt[462];','extra[462],opt[462];').replace('peak[j]=-1,opt[j]=-1e8','peak[j]=-1,extra[j]=opt[j]=-1e8').replace('opt[j]=max(opt[j],T[next][s]+bonus);','if(i<6)extra[j]=max(extra[j],V[next][s]+bonus);else opt[j]=max(opt[j],T[next][s]+bonus);').replace(' for(int k=0;k<3;k++){',' for(int j=210;j<462;j++)b[j]=max(b[j],extra[j]),c[j]=max(c[j],opt[j]);\n for(int k=0;k<3;k++){').replace('if(k==0)copy(opt+210,opt+462,c+210);','')
Path('family.cpp').write_text(s)
