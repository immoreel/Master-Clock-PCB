#pragma once
struct FakeWire {
 int count=0,total=0;
 uint8_t bytes[32],image[1024]={};
 bool failed=false;
 void begin(){}
 void setWireTimeout(long,bool){}
 void setClock(long){}
 void beginTransmission(int addr){assert(addr==60);count=0;}
 void write(uint8_t a){assert(count<32);bytes[count++]=a;}
 void write(const uint8_t* b,int n){for(int i=0;i<n;i++)write(b[i]);}
 int endTransmission(){
  if(failed)return 1;
  if(bytes[0]==64){assert(count==17);memcpy(image+(total%1024),bytes+1,16);total+=16;}
  return 0;
 }
} Wire;
