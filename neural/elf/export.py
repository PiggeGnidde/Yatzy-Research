from pathlib import Path
s=Path('gp.h').read_text().replace(' #ifdef CUT',' if(ix<420)qv[58]=(2*qv[41]+qv[61])>>2;\n #ifdef CUT')
Path('features.h').write_text(s)
