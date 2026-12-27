from pathlib import Path
src=Path('adaptive/policy.h').read_text()
s=src[:src.index(' if(k==2||')]+''' if(k==2){high=max(high,stop[j]);return choice;}
 high=stop[j];choice=ids[j][row[j]];
 for(int u:legal[j])if(5-len[u]<=samples){
  int value=expected[u];
  if(value>high||(value==high&&u<choice))choice=u,high=value;
 }
 return choice;
 }
};
'''
Path('probe.h').write_text(s)
Path('probe.cpp').write_text(Path('run.cpp').read_text().replace('policy.h','probe.h'))
