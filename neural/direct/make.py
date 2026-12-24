import base64,sys
m,h,ev=sys.argv[1:]
src=open('demo.in').read().replace('WIDTH_H',h).replace('EV_MODEL',ev).replace('MODEL_BYTES',base64.b64encode(open(m+'.nn','rb').read()).decode())
open('Yatzy-Direkt.html','w').write(src)
