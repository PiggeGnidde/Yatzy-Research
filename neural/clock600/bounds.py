from math import comb
# First and third cost maximum per row count. The second includes the final write scan.
def clock(cost,policy):
 total=0;worst=0
 for h in range(15,0,-1):
  full=h*cost+2*(15-h)
  takes5=h<=13 if policy=='late' else h>=7
  leaf=h*(cost-1)+2*(15-h)
  def second(include):
   return full+31*2+sum(comb(5,d)*(6**d*leaf+24*d+2) for d in range(1,5+include))
  total+=full*2+31*cost+second(takes5)
  worst=max(worst,second(takes5))
 print(policy,cost,total,total/1e8,worst,worst/1e8)
 assert total<=60000000000
# Using every turn maximizes time because removing an early second decision loses
# a whole scan and only moves a search to a later, cheaper turn (or skips it).
clock(31616,'early')
clock(31611,'late')
# Conservative upper limit even if bonus shifts to a higher row count
print('four1',46*(153+31416*147),1290*(153+31416*147)+630)
