import gzip,base64
open('Avkoda-Bellman.html','w').write(open('view.tpl').read().replace('APPJS',open('app.js').read()).replace('BINARY',base64.b64encode(gzip.compress(open('values.bin','rb').read())).decode()))
