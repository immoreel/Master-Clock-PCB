#pragma once
#include <Wire.h>
#include <avr/pgmspace.h>
namespace display {
// Five columns per glyph, LSB at the top. Only one 8-pixel row in RAM.
static const uint8_t font[][5] PROGMEM={
 {62,81,73,69,62},{0,66,127,64,0},{98,81,73,73,70},{34,65,73,73,54},{24,20,18,127,16},
 {39,69,69,69,57},{62,73,73,73,48},{1,113,9,5,3},{54,73,73,73,54},{6,73,73,73,62},
 {126,9,9,9,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},{127,73,73,73,65},
 {127,9,9,9,1},{62,65,73,73,122},{127,8,8,8,127},{0,65,127,65,0},{32,64,64,64,63},
 {127,8,20,34,65},{127,64,64,64,64},{127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},
 {127,9,9,9,6},{62,65,81,33,94},{127,9,25,41,70},{38,73,73,73,50},{1,1,127,1,1},
 {63,64,64,64,63},{31,32,64,32,31},{127,32,24,32,127},{99,20,8,20,99},{3,4,120,4,3},
 {97,81,73,69,67},{64,32,16,8,4},{0,65,34,20,8},{35,19,8,100,98},{20,8,62,8,20},
 {0,0,96,0,0},{8,8,8,8,8},{0,0,0,0,0}
};
struct View {
  uint16_t bpm;
  uint8_t div,swing,width,target,menu,beat,source;
  bool running,cv1,cv2,dirty;
};
struct Screen {
  View v{};
  uint8_t row[128],x=0,page=0,chunk=0;
  bool ok=false,active=false;
  static uint8_t code(char c){
    if(c>='0'&&c<='9')return c-'0';
    if(c>='A'&&c<='Z')return c-'A'+10;
    return c=='/'?36:c=='>'?37:c=='%'?38:c=='*'?39:c=='.'?40:c=='-'?41:42;
  }
  void put(char c,bool big=false){
    uint8_t g=code(c);
    for(uint8_t i=0;i<6;i++) {
      uint8_t col=i==5?0:pgm_read_byte(&font[g][i]);
      if(big){
        uint16_t wide=0;
        for(uint8_t j=0;j<7;j++)if(col&(1<<j))wide|=uint16_t(3)<<(2*j);
        col=page==1?uint8_t(wide):uint8_t(wide>>8);
        if(x<128)row[x++]=col;
      }
      if(x<128)row[x++]=col;
    }
  }
  void text(const char *s){char c;while((c=pgm_read_byte(s++)))put(c);}
  void number(uint16_t n,bool big=false){
    if(n>=100)put('0'+n/100,big);
    if(n>=10)put('0'+(n/10)%10,big);
    put('0'+n%10,big);
  }
  void render(){
    memset(row,0,sizeof row);x=0;
    switch(page){
      case 0:
        text(PSTR("MASTER CLOCK  V1.4"));
        if(v.dirty){x=120;put('*');}break;
      case 1: case 2:
        x=6;number(v.bpm,true);
        x=52;
        if(page==1)text(PSTR("BPM"));
        else text(v.running?PSTR("RUN"):PSTR("STOP"));
        x=94;
        if(page==1)text(v.source==mc::MIDI?PSTR("MIDI"):v.source==mc::HOLD?PSTR("HOLD"):v.cv1?PSTR("CV1"):PSTR("INT"));
        else for(uint8_t i=0;i<4;i++){memset(row+x,(v.running && i==(v.beat&3))?126:66,5);x+=8;}
        break;
      case 3:memset(row,8,128);break;
      case 4:
        put(v.menu==1?'>':' ');text(PSTR("CLK4  "));
        put(v.div<2?'X':'/');number(v.div<2?(4>>v.div):(1<<(v.div-2)));
        if(v.cv2 && v.target==mc::DIVISION)text(PSTR("  CV2"));
        break;
      case 5:
        put(v.menu==2?'>':' ');text(PSTR("SWING "));number(v.swing);put('%');
        if(v.cv2 && v.target==mc::SWING)text(PSTR("  CV2"));
        break;
      case 6:
        put(v.menu==3?'>':' ');text(PSTR("CV2   "));
        text(v.target==mc::SWING?PSTR("SWING"):v.target==mc::DIVISION?PSTR("DIV4"):PSTR("PULSEW"));
        if(v.cv2)text(PSTR(" ON"));break;
      case 7:
        text(PSTR(" PULSE "));number(v.width);text(PSTR(" MS MAX"));break;
    }
  }
  bool begin(){
    static const uint8_t init[] PROGMEM={0xae,0xd5,0x80,0xa8,63,0xd3,0,0x40,0x8d,0x14,0x20,2,0xa1,0xc8,0xda,0x12,0x81,0xcf,0xd9,0xf1,0xdb,0x40,0xa4,0xa6,0xaf};
    Wire.begin();Wire.setClock(400000UL);Wire.setWireTimeout(5000,true);
    Wire.beginTransmission(0x3c);Wire.write(uint8_t(0));
    for(uint8_t i=0;i<sizeof(init);i++)Wire.write(pgm_read_byte(init+i));
    ok=Wire.endTransmission()==0;
    return ok;
  }
  void start(const View &view){v=view;active=true;page=chunk=0;}
  void service(){
    if(!ok||!active)return;
    Wire.beginTransmission(0x3c);
    if(!chunk) {
      render();
      Wire.write(uint8_t(0));Wire.write(0xb0|page);Wire.write(0);Wire.write(0x10);
    } else {
      Wire.write(0x40);Wire.write(row+16*(chunk-1),16);
    }
    if(Wire.endTransmission()!=0){active=ok=false;return;}
    if(++chunk==9){chunk=0;if(++page==8)active=false;}
  }
};
}
