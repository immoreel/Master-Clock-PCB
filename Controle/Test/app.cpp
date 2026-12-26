#include <cstdio>
#include <cassert>
#include <cstring>
#include <cstdint>
#define F_CPU 16000000UL
#define ATOMIC_BLOCK(x) if(true)
#define _BV(a) (1<<(a))
enum {A0,A1,OUTPUT,INPUT_PULLUP,FALLING,LOW,OCF1A,OCIE1A,WGM12,CS11};
int TCCR1A,TCCR1B,TCNT1,OCR1A,TIFR1,TIMSK1;
uint8_t PORTB,PORTD,PIND=255;
uint32_t t=0;
uint32_t millis(){return t;}
int analogRead(int){return 0;}
void digitalWrite(int,int){}
void pinMode(int,int){}
int digitalPinToInterrupt(int n){return n;}
void attachInterrupt(int,void(*)(),int){}
struct FakeSerial {
 void begin(int n){assert(n==31250);}
 int availableForWrite(){return 63;}
 void write(int){}
 int read(){return -1;}
 int available(){return 0;}
} Serial;
struct Storage {
 uint8_t mem[6]={66,132,0,3,15,2};
 uint8_t read(int i){return mem[i];}
 void update(int i,uint8_t v){mem[i]=v;}
} EEPROM;
#include "../../Firmware/master-clock-firmware/Application.h"
void advance(int ms){while(ms--){t++;for(int i=0;i<10;i++)app::interruptSlot();app::poll();}}
void press(int p){PIND&=~(1<<p);advance(40);PIND=255;advance(40);}
int main(){
 using namespace app;
 begin();assert(ui.manual.bpm==132&&ui.target==2&&OCR1A==199);
 advance(155);assert(Wire.total==1024);
 FILE *f=fopen("display.raw","wb");assert(f);fwrite(Wire.image,1,1024,f);fclose(f);
 PIND=247;encoder();PIND=255;advance(1);assert(ui.manual.bpm==133);
 press(4);assert(menu==1);press(4);assert(menu==2);press(4);assert(menu==3);
 press(4);assert(menu==0);press(6);assert(PORTB&16);advance(5200);assert(EEPROM.mem[1]==132);
 press(6);assert(!(PORTB&31)&&!(PORTD&128));assert(EEPROM.mem[1]==133);
 for(int j=0;j<6;j++){press(5);advance(420);} assert(ui.manual.bpm==120);
 press(4);advance(3010);assert(menu==0);
 Wire.failed=true;advance(200);assert(!lcd.ok);press(6);assert(clockEngine.running);Wire.failed=false;
 advance(2010);assert(lcd.ok&&clockEngine.running);
 puts("PASS v1.3 settings, delayed save, tap x6, encoder, 4 menus, timeout, transport, 1024 display bytes, missing screen and recovery.");
}
