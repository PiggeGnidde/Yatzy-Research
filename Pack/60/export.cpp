#include "policy.h"
int main(){
 init();ifstream in("training",ios::binary);ofstream out("X",ios::binary),loss("Y",ios::binary);
 Sample s;while(in.read((char*)&s,sizeof s)){
 State t(s.i,s.m,s.b,s.r);for(int j=0;j<3;j++){
 X a=features(t,min(j,t.len-1));float y=j<t.len?s.loss[t.A[j].a]:-1;
 out.write((char*)&a,sizeof a);loss.write((char*)&y,4);}
 }}
