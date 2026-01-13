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

#define GFXFF 1
#include "SevenSegmentRegular_13Oct2420pt7b.h"
#define SS1 &SevenSegmentRegular_13Oct2420pt7b
#include "Font5x7FixedMono.h"
#define A1 &Font5x7FixedMono
#define COLOUR_GREY       0x2925 
#define BUTTON_GREY       0x0841
#define OL_GREY 0xBDD7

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

const char *label[4] = {"1","2","3","4"};
const char *label3[3] = {"On","Off",""};
const char *label2[3] = {"","",""};
    int eng1 = 1;
    int eng2 = 0;
    int eng3 = 1;
    int eng4 = 0;
    int rng1 = 0;
    int rng2 = 0;
    int rng3 = 0;
    int rng4 = 0;
    int ignit = 0;
    int *value[4] = {&eng1,&eng2,&eng3,&eng4}; 
    //non updating int value[4] = {eng1,eng2}; same for red boot loop
    //int *valuePointer = value; 
    //red boot loop *valuepointer
    int *rng[4] = {&rng1,&rng2,&rng3,&rng4};
    int values[3] = {0,1,2};
    int colours[4] = {TFT_WHITE,TFT_GREEN,TFT_BLACK,TFT_BLACK};
abEngIgnit engIgnit (20,100);

void setup(){
  Serial.begin(115200);
    pinMode(TFT_BL,OUTPUT);
  analogWrite(TFT_BL, 256);
  disp.init();
  disp.invertDisplay(1);
  delay(100);
  disp.setRotation(dispRotation); //breadboard 1 pcb 3?
  disp.fillScreen(TFT_BLACK);
  rSwMNInit(20,20,&label[0],label2);
    rSwMNDraw(20,20,&label[0],&eng1,values,colours);
  rSwMNInit(50,20,&label[1],label3);
    rSwMNDraw(50,20,&label[1],&eng1,values,colours);
    engIgnit.initQ(&ignit,value,rng); 
    //non updating engIgnit.initD(&ignit,value,*rng); //red boot loop engIgnit.initD(&ignit,&valuePointer,*rng);(2)engIgnit.initD(&ignit,valuePointer,*rng);
}

void loop(){
    engIgnit.runQ();
    eng1++;
    if(eng1>1){
      eng1 = 0;
    }
    eng2++;
    if(eng2>1){
      eng2 = 0;
    }
    eng3++;
    if(eng3>1){
      eng3 = 0;
    }
    eng4++;
    if(eng4>1){
      eng4 = 0;
    }
    //Serial.print("Class Eng2: ");
    //Serial.println(engIgnit.eng[1]);
    delay(1000);
}