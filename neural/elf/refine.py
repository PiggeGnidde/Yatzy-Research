from pathlib import Path
s=Path('train.py').read_text().replace("data=np.memmap('data',mode='r',dtype='f').reshape(-1,65)","data=np.memmap('matched',mode='r',dtype='f').reshape(-1,2,65)").replace("size=384)];","size=256)].reshape(-1,65);")
s=s.replace('g=np.clip(e,-1.5,1.5)','g=np.clip(e.reshape(-1,2)@np.array([1,-1],dtype="f"),-1.5,1.5);g=np.stack([g,-g],1).ravel()+.05*np.clip(e,-1.5,1.5)')
s=s.replace("'weights'","'paired'")
exec(s)
