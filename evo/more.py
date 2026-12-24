s=open("old.h").read().replace(" if(a==0)describe=false;",''' A(live&&bal<0&&z>0,"catch up");A(live&&nu<=2&&z<0&&bal+z<0,"short late");
 A(live&&bal+z>=0&&nu<=3,"par last three");A(live&&bal+z>=3&&nu<=3,"ahead last three");
 A(live&&nu>=3&&bal+z>=0,"early par");A(live&&bal+z<-3,"well below");
 A(live&&nu<=3&&bal+z<-3,"late well below");A(live&&bal+z==0,"exact par");
 A(live&&nu<=2&&bal<0?max(0,z):0,"late catchup");
 A(live&&nu>=4?min(0,z):0,"early deficit");
 A(x>=5,"5 or 6");A(x==6,"six");A(x==3,"three");A(x==4,"four");
 A(!live?z:0,"settled delta");A(!live&&nu==1,"settled last");
 A(live&&nu==1&&b+2*x>=63,"last need pair");A(live&&nu==1&&b+3*x<63,"last need four");
 A(live&&nu==1&&b+4*x<63,"last need five");
 A(live&&nu<=2&&c==3,"late three");A(live&&bal>=6&&z<0,"spare six");
 A(nu>=4&&c==2,"early two");A(live&&n<=3,"last rounds upper");
 if(a==0)describe=false;''')
s=s.replace(' end=f;describe=false;', ''' f=190;
 A(!o&&!(m&(~63)),"only upper rows closed face");
 A(o&&b<63&&nu<=2&&bal<0,"need catchup");
 A(o&&nu==1&&b+2*x>=63,"last only pair");
 A(o&&nu==1&&b+3*x<63,"last need four");
 A(o&&nu==1&&b+4*x<63,"last need five");
 A(o&&nu==1&&b+3*x==63,"last need exactly three");
 A(o&&nu<=2&&b>=63,"late secured");A(o&&nu<=2&&b<63&&bal==0,"late balanced");
 A(o&&c==1&&r==1,"single second");A(o&&c==1&&n<=5,"single late");
 A(o&&c==2&&bal>=x,"pair with surplus");A(o&&c>=3&&bal>=x,"trips with surplus");
 A(o&&n>=10,"early open");A(o&&x<=2,"low open");A(o&&nu==1&&b>=63,"settled last");
 A(o&&c==2&&r==1,"open pair second");
 A(o&&c==2&&nu==1,"last upper pair");
 A(o&&nu>=4&&x<=3,"low early");
 A(o&&nu==1&&bal<0?c:0,"last catchup count");
 A(!o&&c>1&&!op(14)&&!op(12)&&!op(9),"closed pair no major target");
 A(!o&&c>1&&x<=3,"low closed pair");
 A(!o&&c>=2&&!op(14),"closed no Yatzy");
 A(!o&&x==6&&op(6),"closed six pair open");
 A(o&&x==6&&op(6),"six open pair open");
 A(o&&op(14)?c:0,"open yatzy count");A(o&&op(9)?c:0,"open quads count");
 A(!o&&c>=2&&op(12)&&x>=4,"high house pair");
 A(!o&&c>=3&&op(12),"closed trips house");
 A(!o&&c>=2&&op(9)&&x>=4,"high quad pair");
 A(!o&&c>=2&&op(8)&&x>=5,"high trip pair");
 A(!o&&c>=2&&op(7)&&x>=5,"high two pair");
 A(op(14)&&n<=3?c:0,"late yatzy count");A(op(14)&&n<=2&&c>=2,"last two yatzy pair");
 A(op(9)&&n<=2?c:0,"last two quads count");
 A(op(9)&&c>=3?x:0,"quad open trips face");A(op(12)&&c==3?x:0,"house trips face");
 A(nu==0&&c>=2,"no upper pair");A(nu==0&&x>=5,"no upper high");A(!o&&n<=3,"late closed");
 A(n<=3&&op(13)&&c>=2,"late chance pair");A(n==1&&op(12)&&c>=2,"only house pair");
 A(n==1&&op(9)?c:0,"only quads count");A(n==1&&op(8)?c:0,"only trips count");
 A(n==1&&op(6)&&x==6,"only pair six");A(n==1&&op(7)&&x>=4,"only two pairs high");
 end=94;describe=false;''').replace('f=end;describe=meta;', 'f=end;describe=meta;')
s=s.replace(' A(op(12)&&d.p[12]>=21', ' A(op(12)&&d.p[12]>=21')
s=s.replace('\n}', '''
 f=166;a=0;
 A(n==1&&u,"only upper reroll");
 A(n<=2&&u,"last two with upper");A(nu==n,"all upper reroll");
 A(!op(14)&&!op(9)&&!op(12),"no major target");
 A(!op(14),"no yatzy");A(nu==1,"last upper reroll");
 A(n==1&&op(6),"only pair reroll");A(n==1&&op(7),"only two pairs reroll");
 A(n==1&&op(13),"only chance reroll");
 a=1+pc(d.mask)+op(11)+op(10)+!!d.lo;
 A(n<=3&&op(13),"5+ late chance");A(n==1&&op(13)&&r==2,"5+ only chance first");
 A(op(6)&&op(7),"5+ pair both");A(op(6)&&r==2,"5+ pair early");
 A((d.mask&96)==96,"5+ both");A(op(7)&&d.lo,"5+ two pairs made");
 a++;A(n<=3&&op(13),"4+ late chance");A(n==1&&op(13)&&r==1,"4+ only chance second");A(op(13)&&r==1,"4+ chance second");
 A(op(7)&&r==1,"4+ two pairs second");
 a++;A(op(12)&&d.p[12]&&n<=5,"late house");A(op(12)&&d.p[12]&&r==1,"second house");
 A(op(7)&&d.p[7]==22,"best two pairs");A(op(9)&&d.p[9]>=16,"high quads");
 A(op(8)&&d.p[8]==18,"six trips");
}''')
s=s.replace('if(describe)names.push_back(title());','if(describe){int idx=(r?256:0)+f;if(names.size()<=idx)names.resize(idx+1);names[idx]=title();}')
open('features.h','w').write(s)
