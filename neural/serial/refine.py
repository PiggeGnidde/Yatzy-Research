from core import activation
def refine(s):
 s=s.replace('module control(input clk','module control(output reg fine,input clk').replace('module net(input correction','module net(input fine,input correction').replace('wire go,ready,correction;', 'wire go,ready,correction,fine;')
 a=activation(0).split('delta=')[1].split(';')[0]
 b=activation(1).split('delta=')[1].split(';')[0]
 s=s.replace('delta='+b+';', 'delta=fine?('+a+'):('+b+');')
 s=s.replace('assign go=state','reg closegap;\n assign go=state')
 s=s.replace('0:if(start)begin','0:if(start)begin fine<=0;closegap<=0;')
 s=s.replace('if(score>winner||','''if(score>winner+32)closegap<=0;
 else if(rankkey!=tiekey&&score>=winner-32)closegap<=1;
 if(score>winner||''')
 s=s.replace('if(action==46)begin done<=1;state<=0;end','''if(action==46)begin
 if(closegap&&!fine)begin fine<=1;action<=rolls==0?32:0;state<=1;winner<=-1000000;tiekey<=0;end
 else begin done<=1;state<=0;end end''')
 return s
