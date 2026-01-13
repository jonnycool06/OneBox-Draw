#include <Arduino.h>
#include "drawDeps.h"
#include <BitsAndDroidsFlightConnector.h>
#include "OBDraw.h"

BitsAndDroidsFlightConnector sim = BitsAndDroidsFlightConnector();

TFT_eSPI disp = TFT_eSPI();
TFT_eSprite switchSprite = TFT_eSprite(&disp);
TFT_eSprite switchSprite2 = TFT_eSprite(&disp);
TFT_eSprite rotarySprite = TFT_eSprite(&disp);
TFT_eSprite rotarySpriteS = TFT_eSprite(&disp);

//#define BB
//#define PCB1
#define PCB2

#ifdef PCB1
  #define I2C_SDA 17
  #define I2C_SCL 18
  #define RST_N_PIN 8
  #define INT_N_PIN 16
  #define TFT_BL 13
  #define brightnessButtonPin 3
  #define pageUpButtonPin 1
  #define funcCyanPin 2
  #define funcMagPin 5
  #define modeButtonPin 1
  #define modeDownButtonPin 2
  #define funcRedPin 6
  #define apButtonPin 3
  #define atButtonPin 5
  #define rotLButtonPin 40
  #define rotRButtonPin 15
  #define dispRotation 1
  #define touchRotation 1
#endif
#ifdef PCB2
  #define I2C_SDA 17
  #define I2C_SCL 18
  #define RST_N_PIN 8
  #define INT_N_PIN 16
  #define TFT_BL 14
  #define brightnessButtonPin 16
  #define pageUpButtonPin 1
  #define funcCyanPin 2
  #define funcMagPin 4
  #define funcRedPin 6
  #define modeButtonPin 7
  #define modeDownButtonPin 0
  #define apButtonPin 5
  #define atButtonPin 3
  #define rotLButtonPin 40
  #define rotRButtonPin 15
  #define dispRotation 3
  #define touchRotation 1
#endif
#ifdef BB
  #define I2C_SDA 8 //17
  #define I2C_SCL 17 //8
  #define RST_N_PIN 18 //18
  #define INT_N_PIN 13 //13
  #define TFT_BL 3
  #define brightnessButtonPin 3
  #define pageUpButtonPin 0
  #define funcCyanPin 5
  #define funcMagPin 6
  #define atButtonPin 7
  #define modeButtonPin 1
  #define modeDownButtonPin 2
  #define pageUpButtonPin 0
  #define funcRedPin 4
  #define rotLButtonPin 40 //15
  #define rotRButtonPin 15 //40
  #define apButtonPin 16
  #define dispRotation 1
  #define touchRotation 3
#endif

void setup(){
  Serial.begin(115200);
    pinMode(TFT_BL,OUTPUT);
  analogWrite(TFT_BL, 256);
  disp.init();
  disp.invertDisplay(1);
  delay(100);
  disp.setRotation(dispRotation); //breadboard 1 pcb 3?
  disp.fillScreen(TFT_BLACK);
  
}

void loop(){
  static bool draw = true;
  static int var2 = 0;
  static int values[] = {0,1,2,3};
  static int angles[] = {-45,0,45,90};
  static const char* labels2[] = {"OFF","AUTO","ON","FRCE"};
  static switchRotary3 rotswitch(150,50,&var2,values,angles,labels2,true);
 
  static int var = 0;
  static int warn = 1;
  const char* labels[] = {"","ON"};
  const char* warns[] = {"","INOP"};
  static bgOhPbM bButton(90,50,&var,NULL,labels,NULL,0);
  static bgOhPbM bButton2(50,50,&var,&warn,labels,warns,0);

  if(draw){
    bButton.init();
    bButton2.init();
    rotswitch.init();
    draw = false;
  }
  if(var == 1){
    var = 0;
  } else {
    var = 1;
  }
  if(warn == 1){
    warn = 0;
  } else {
    warn = 1;
  }
  var2++;
  if(var2 > 3){
    var2 = 0;
  }
  bButton2.run();
  bButton.run();
  rotswitch.run();
  delay(500);

  /*disp.drawRoundRect(48,48,34,39,6,OL_GREY);
  disp.fillRoundRect(50,50,30,35,4,BUTTON_GREY);
  disp.setTextDatum(1);disp.setTextColor(TFT_WHITE);disp.setFreeFont(A1);
  disp.drawString("ON",64,57);
  disp.setTextColor(TFT_ORANGE);
  disp.drawString("PRS",64,71);*/
}