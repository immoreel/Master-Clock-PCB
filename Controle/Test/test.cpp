#include <cassert>
#include <cstdio>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <cstring>
#include <cstdlib>
using std::vector;
enum {A0=0,A1=1};
uint32_t tm;
vector<int> rise[5],fall[5],clocks,transportBytes;
bool runningPin,pin[5];
int cv[2]={},reads[2]={},previous=-1;
int analogRead(int p){++reads[p];if(previous!=p){previous=p;return 1023-cv[p];}return cv[p];}
void output(uint8_t i,bool high){
 assert(i<5 && pin[i]!=high);pin[i]=high;
 (high?rise[i]:fall[i]).push_back(tm);
}
void sendByte(uint8_t v){if(v==248)clocks.push_back(tm);else transportBytes.push_back(v);}
void gate(bool value){runningPin=value;}
#include "../../Firmware/master-clock-firmware/Clock.h"
using namespace mc;
Engine e;
void go(int n,int cmd=-1){for(int i=1;i<=n;++i){++tm;e.slot(i==n?cmd:-1);}}
void start(Settings s,bool external=false){
 e=Engine{};tm=0;clocks.clear();transportBytes.clear();
 for(int i=0;i<5;i++){pin[i]=false;rise[i].clear();fall[i].clear();}
 e.configure(Timing(s),false);e.transport(START,external);assert(runningPin);
}
int main(){
 int runs=0;
 for(int bpm:{20,60,120,180,300})for(int di=0;di<6;di++)for(int sw:{0,25,50})for(int width:{5,15,100}){
  start({uint16_t(bpm),uint8_t(di),uint8_t(sw),uint8_t(width)});
  go(9+(25000*192+bpm-1)/bpm);
  assert(clocks.size()==192&&clocks.front()==10);
  for(int j=0;j<192;j++)assert(clocks[j]==10+(j*25000+bpm-1)/bpm);
  int stride[]={24,48,96,divisions[di],12};
  for(int i=0;i<5;i++){
   assert(rise[i].size()==192/stride[i]&&rise[i][0]==10);
   assert(fall[i].size()==rise[i].size());
   for(int j=0;j<int(rise[i].size());j++){
    int delay=(stride[i]<24 && (j&1))?int(25000.0*stride[i]/bpm*sw/150+.5):0;
    assert(abs(rise[i][j]-clocks[j*stride[i]]-delay)<=1);
    assert(fall[i][j]>rise[i][j] && fall[i][j]-rise[i][j]<=width*10);
    if(width<100||i<3)assert(fall[i][j]-rise[i][j]==width*10);
    if(j)assert(rise[i][j]-fall[i][j-1]>=19);
   }
  }runs++;
 }
 printf("PASS %d internal combinations, 8 beats each. Every edge, pulse width limits, swing and all 6 divisions.\n",runs);
 start({20,2,0,15});go(1210);e.configure(Timing({300,2,0,15}),true);go(20);
 assert(clocks.size()==2);printf("PASS 20 -> 300 BPM at +120 ms, %zu new clock in 2 ms (was 14).\n",clocks.size()-1);
 go(1000);for(unsigned i=2;i<clocks.size();i++)assert(clocks[i]-clocks[i-1]>=83);
 start({120,2,0,15});go(10);
 uint32_t seed=1;
 for(int j=0;j<50000;j++){seed=seed*1664525u+1013904223u;
  Settings v={uint16_t(20+seed%281),uint8_t(seed%6),uint8_t(seed%51),uint8_t(5+seed%96)};
  e.configure(Timing(v),true);go(20);
 }
 for(unsigned i=1;i<clocks.size();i++)assert(clocks[i]-clocks[i-1]>=83);
 puts("PASS 50000 rapid changes of tempo, division, swing and width. No internal tick interval below 8.3 ms.");
 for(int bpm:{20,60,120,180,300}){
  start({120,2,0,15},true);go(5,CLOCK);
  for(int j=1;j<=48;j++)go((j*25000/bpm)-((j-1)*25000/bpm),CLOCK);
  assert(e.source==MIDI&&clocks.size()==49);
  int last=clocks.back();go(25000*24/bpm);
  assert(e.source==HOLD&&runningPin);
  int gap=clocks[49]-last;
  assert(gap>=25000/bpm && gap<=int(1.26*25000/bpm)+2);
  assert(abs(int(clocks.size())-73)<=1);
  printf("PASS MIDI loss %d BPM, first gap %.1f ms, still running.\n",bpm,gap/10.);
  while(e.sinceTick!=0)go(1);
  unsigned prev=clocks.size();go(3,CLOCK);assert(clocks.size()==prev&&e.source==MIDI);
  go(25000/bpm,CLOCK);assert(clocks.size()==prev+1);
  go(1,STOP);assert(!runningPin&&!e.running);
  for(int i=0;i<5;i++)assert(!pin[i]);
  int save=e.pos;go(5,CONT);assert(e.pos==save&&runningPin);
  go(5,START);assert(e.pos==0&&runningPin);
  go(3,CLOCK);assert(e.pos==1);
 }
 puts("PASS MIDI reconnect without immediate duplicate, Stop, Continue, Start and pulse clearing.");
 Controls u;u.manual.bpm=135;u.manual.div=3;u.manual.swing=25;u.target=WIDTH;
 auto feed=[&](int a,int b){cv[0]=a;cv[1]=b;for(int j=0;j<8;j++)u.sample();return u.effective();};
 for(int val=5;val<=1023;val++){
  Settings v=feed(val,val);
  assert(v.bpm==20+int((val-5)*280.0/1018+0.5));
  assert(v.width==5+int((val-5)*95.0/1018+0.5));
 }
 assert(reads[0]==1019*16&&reads[1]==reads[0]);
 assert(feed(3,3).bpm==20);assert(feed(2,2).bpm==135);
 assert(feed(4,4).width==15);assert(feed(5,5).width==5);
 for(int val:{5,512,1023}){Settings v=feed(0,val);start(v);go(1200);
   assert(fall[0][0]-rise[0][0]==10*v.width);printf("PASS PulseW ADC %d -> %d ms on CLK1\n",val,v.width);}
 u.target=SWING;assert(feed(0,1023).swing==50&&feed(0,0).swing==25);
 u.target=DIVISION;assert(feed(0,1023).div==5&&feed(0,0).div==3);
 puts("PASS both ADC reads per channel with intentional bad first conversion, CV1 range, hysteresis and manual restore.");
}
