from pathlib import Path as P
s=P('fit.cpp').read_text().replace('changes[33]','changes[129]').replace('z+512+31','z+2048+31').replace('idx<33','idx<129').replace('k<33','k<129').replace('step=k-16','step=k-64').replace('step*n/64','step*n/256')
P('wide.cpp').write_text(s)
