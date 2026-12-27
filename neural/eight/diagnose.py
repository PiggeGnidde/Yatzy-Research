from learn import *
import csv
L=starts[starts>=len(X)-60000][0]
rows=starts[starts>=L]-L
print('test',len(rows),len(X)-L)
print('weight ratio',wt[gap>5].sum()/wt.sum())
with open('regret.csv','w') as f:
 out=csv.writer(f);out.writerow(['model','cases','mean_loss','chosen_gap_gt_5','max_loss','mae_close','mae_far'])
 for name in ['r32_16_8','control','ignore','pair','book16','book32','book64','thin16','thin32']:
  q=np.array(open(name+'.txt').read().split()[3:],dtype='f')
  p=[q[:1664].reshape(52,32)/64,q[1664:-16].reshape(32,16)/64,q[-16:,None]/128]
  pred=np.floor(forward(X[L:],p)[2].ravel()*192+.5)/16
  err=pred-a[L:,3]
  values=pred+np.rint(a[opt[L:],3]-a[L:,3]-gap[L:])
  # earliest maximizing row
  mx=np.repeat(np.maximum.reduceat(values,rows),np.diff(np.r_[rows,len(values)]))
  win=np.minimum.reduceat(np.where(values==mx,np.arange(len(values)),len(values)),rows)
  loss=gap[L:][win];close=gap[L:]<=5
  out.writerow([name,len(loss),loss.mean(),sum(loss>5),loss.max(),abs(err[close]).mean(),abs(err[~close]).mean()])
