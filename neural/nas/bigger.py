from long import race
if __name__=='__main__':
 designs=[(62,21,15,4,4,0),(61,19,12,4,4,2),(64,22,18,4,4,0),(57,14,12,4,3,0),(62,14,10,4,3,0),(64,16,14,3,3,2),(62,17,14,4,4,0),(60,14,9,4,4,2)]
 rows=[('e'+str(i),'E',*a,16000,15,331+i) for i,a in enumerate(designs)]
 race('bigger',rows,8)
