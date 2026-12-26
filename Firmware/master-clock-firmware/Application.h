#pragma once
#if F_CPU != 16000000UL
#error Select the 16 MHz Nano configuration
#endif
// Direct port writes on the two supported 328P Nano pin maps.
// Preserve UART, encoder pull-ups and all other bits.
inline void output(uint8_t i,bool high) {
  if(i==0){if(high)PORTD|=0x80;else PORTD&=0x7f;}
  else {uint8_t mask=1U<<(i-1);if(high)PORTB|=mask;else PORTB&=uint8_t(~mask);}
}
inline void gate(bool high){if(high)PORTB|=16;else PORTB&=uint8_t(~16);}
inline void sendByte(uint8_t b){if(Serial.availableForWrite()>0)Serial.write(b);}
#include "Clock.h"
#include "Screen.h"

namespace app {
mc::Controls ui;
mc::Engine clockEngine;
display::Screen lcd;
uint8_t menu=0;
bool dirty=false;
uint32_t changedAt=0,menuAt=0;
volatile int8_t delta=0;
volatile bool tapEvent=false,pressEvent=false;
volatile uint32_t whenTap=0;
struct Button{
  bool down=false;
  uint8_t lock=0;
  bool press(bool now){
    if(lock){--lock;return false;}
    if(now==down)return false;
    down=now;lock=30;return down;
  }
} startBtn,tapBtn,encBtn;
void encoder(){
  if(!(PIND&8)){if(delta<100)++delta;}
  else if(delta>-100)--delta;
}
void interruptSlot(){
  clockEngine.slot(Serial.available()?Serial.read():-1);
  static uint8_t sub=0;
  if(++sub!=10)return;
  sub=0;
  uint8_t buttons=uint8_t(~PIND);
  if(startBtn.press(buttons&64))clockEngine.transport(clockEngine.running?mc::STOP:mc::START,false);
  if(tapBtn.press(buttons&32)){whenTap=millis();tapEvent=true;}
  if(encBtn.press(buttons&16))pressEvent=true;
}
void restore(){
  if(EEPROM.read(0)!=0x42)return;
  uint16_t b=EEPROM.read(1)|(uint16_t(EEPROM.read(2))<<8);
  uint8_t d=EEPROM.read(3),s=EEPROM.read(4),t=EEPROM.read(5);
  if(b>=20 && b<=300 && d<6 && s<=50 && t<=2){
    ui.manual=mc::Settings{b,d,s,15};ui.target=t;
  }
}
void save(){
  // Retain the v1.3 layout. Never save a modulated or MIDI-derived tempo.
  EEPROM.update(0,0);
  EEPROM.update(1,uint8_t(ui.manual.bpm));EEPROM.update(2,ui.manual.bpm>>8);
  EEPROM.update(3,ui.manual.div);EEPROM.update(4,ui.manual.swing);
  EEPROM.update(5,ui.target);EEPROM.update(0,0x42);
}
uint16_t clamp(long v,int a,int b){return v<a?a:v>b?b:v;}
void publish(bool takeLocal){
  static mc::Settings last{0,0,0,0};
  mc::Settings s=ui.effective();
  if(!takeLocal && last.bpm==s.bpm && last.div==s.div &&
     last.swing==s.swing && last.width==s.width)return;
  mc::Timing t(s);
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE){clockEngine.configure(t,takeLocal);}
  last=s;
}
bool tap(uint32_t t){
  static uint32_t times[4];
  static uint8_t n=0;
  if(n && t-times[n-1]>3200)n=0;
  if(n==4){for(uint8_t i=1;i<4;i++)times[i-1]=times[i];--n;}
  times[n++]=t;
  if(n<2 || t==times[0])return false;
  uint32_t span=t-times[0];
  ui.manual.bpm=clamp((60000UL*(n-1)+span/2)/span,20,300);
  return true;
}
void begin(){
  Serial.begin(31250);
  for(uint8_t p=7;p<=12;p++){digitalWrite(p,LOW);pinMode(p,OUTPUT);}
  for(uint8_t p=2;p<=6;p++)pinMode(p,INPUT_PULLUP);
  restore();ui.sample();publish(false);
  lcd.begin();
  attachInterrupt(digitalPinToInterrupt(2),encoder,FALLING);
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
    TCCR1A=0;TCCR1B=0;TCNT1=0;
    OCR1A=199;TIFR1=_BV(OCF1A);TIMSK1=_BV(OCIE1A);
    TCCR1B=_BV(WGM12)|_BV(CS11);
  }
}
void draw(){
  mc::Settings s=ui.effective();
  uint32_t q;mc::Source src;bool run;uint8_t beat;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
    src=clockEngine.source;beat=clockEngine.beat;run=clockEngine.running;
    q=clockEngine.measured?clockEngine.interval:0;
  }
  if(src!=mc::LOCAL && q)s.bpm=(6400000UL+q/2)/q;
  lcd.start(display::View{s.bpm,s.div,s.swing,s.width,ui.target,menu,beat,uint8_t(src),run,ui.cv1.active,ui.cv2.active,dirty});
}
void poll(){
  static uint32_t lastCv=0,lastDraw=0,retry=0;
  uint32_t now=millis(),stamp;
  int8_t d;bool tapped,press,playing;mc::Source src;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
    d=delta;delta=0;tapped=tapEvent;stamp=whenTap;tapEvent=false;
    press=pressEvent;pressEvent=false;playing=clockEngine.running;src=clockEngine.source;
  }
  bool takeLocal=false,edit=false;
  if(menu && uint32_t(now-menuAt)>=3000)menu=0;
  if(press){menu=(menu+1)%4;menuAt=now;}
  if(d){
    if(menu==0 && src!=mc::MIDI && !ui.cv1.active){
      ui.manual.bpm=clamp(int(ui.manual.bpm)+d,20,300);takeLocal=edit=true;
    }
    if(menu==1){ui.manual.div=clamp(int(ui.manual.div)+d,0,5);edit=true;}
    if(menu==2){ui.manual.swing=clamp(int(ui.manual.swing)+5*d,0,50);edit=true;}
    if(menu==3){ui.target=clamp(int(ui.target)+d,0,2);edit=true;}
    menuAt=now;
  }
  if(tapped && src!=mc::MIDI && !ui.cv1.active && tap(stamp))takeLocal=edit=true;
  if(edit){dirty=true;changedAt=now;}
  if(uint32_t(now-lastCv)>=2){
    lastCv=now;
    bool wasActive=ui.cv1.active;
    ui.sample();
    if(!wasActive && ui.cv1.active)takeLocal=true;
    publish(takeLocal);
  } else if(edit)publish(takeLocal);
  if(dirty && !playing && uint32_t(now-changedAt)>=5000){
    save();dirty=false;
  }
  if(!lcd.ok && uint32_t(now-retry)>=2000){retry=now;lcd.begin();}
  if(lcd.ok && !lcd.active && uint32_t(now-lastDraw)>=80){lastDraw=now;draw();}
  lcd.service();
}
}
