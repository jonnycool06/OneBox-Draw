#include <Arduino.h>
#include "drawDeps.h"
#include <BitsAndDroidsFlightConnector.h>
#include "OBDraw.h"
#include "TFT_eSPI.h"

BitsAndDroidsFlightConnector sim = BitsAndDroidsFlightConnector();

TFT_eSPI disp = TFT_eSPI();
TFT_eSprite switchSprite = TFT_eSprite(&disp);
TFT_eSprite switchSprite2 = TFT_eSprite(&disp);
TFT_eSprite rotarySprite = TFT_eSprite(&disp);
TFT_eSprite rotarySpriteS = TFT_eSprite(&disp);
TFT_eSprite rotarySpriteL = TFT_eSprite(&disp);
TFT_eSprite rotarySpriteM = TFT_eSprite(&disp);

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

#define acA32NX 0
#define acA330X 1
#define acA380X 2
#define acA350 3
#define ac787 4
#define ac777 5
#define ac747 6

int acType = ac787;
int values012[] = {0,1,2};
int values01[] = {0,1};
int swAnglesBool1[] = {0,45};
int swAnglesAPU[] = {315,0,45};
const char* labelOnOff[] = {"OFF","ON"};
const char* labelOnAutoOff[] = {"OFF","AUTO","ON"};
int modeColours[] = {TFT_CYAN,TFT_MAGENTA};

  int mgd = 0;
  int spdMach = 1;
  int spdMachOld;
  float spd = 0.83;
  float spdOld;

void setup(){
  Serial.begin(115200);
    pinMode(TFT_BL,OUTPUT);
  analogWrite(TFT_BL, 256);
  disp.init();
  disp.invertDisplay(1);
  delay(100);
  disp.setRotation(dispRotation); //breadboard 1 pcb 3?
  disp.fillScreen(TFT_BLACK);

  switch(acType){
    case ac787:
      boeingBtnColour = BUTTON_GREY;
      boeingLtColour = OL_GREY;
      boeingAcntColour = OL_GREY;
      boeingOffColour = TFT_BLACK;
      obButtonColour = BUTTON_GREY;
      obLightColour = OL_GREY;
      obAccentColour = OL_GREY;
      obOffColour = TFT_BLACK;
    break;
    case ac777:
      boeingBtnColour = BG_777BROWN;
      boeingLtColour = BG_777GREEN;
      boeingAcntColour = BG_777GREEN;
      boeingOffColour = BUTTON_GREY;
      obButtonColour = BG_777BROWN;
      obLightColour = BG_777GREEN;
      obAccentColour = BG_777GREEN;
      obOffColour = BUTTON_GREY;
    break;
    case ac747:
      boeingBtnColour = BG_777BROWN;
      boeingLtColour = BG_747ORANGE;
      boeingAcntColour = BG_747ORANGE;
      boeingOffColour = BUTTON_GREY;
      obButtonColour = BG_747ORANGE;
      obLightColour = BG_747ORANGE;
      obAccentColour = BG_747ORANGE;
      obOffColour = BUTTON_GREY;
    break;
    default:
      boeingBtnColour = BUTTON_GREY;
      boeingLtColour = OL_GREY;
      boeingAcntColour = OL_GREY;
      boeingOffColour = TFT_BLACK;
      obButtonColour = BUTTON_GREY;
      obLightColour = OL_GREY;
      obAccentColour = OL_GREY;
      obOffColour = TFT_BLACK;
    break;
  }
}

void boolValShift(int *val){
  static int tick;
  if(millis() - tick >= 1000){
    if(*val == 0){
      *val = 1;
    } else {
      *val = 0;
    }
    tick = millis();
  }
}

void valScroll(float *val, float *minmax){
  static int tick;
  if(millis() - tick >= 100){
    val += 1;
    if(*val > minmax[1]){
      *val = minmax[0];
    }
    tick = millis();
  }
}


void loop(){
  sim.switchHandling();
  static bool draw = true;

  int x = 50;
  int y = 50;
  static int tick;

  int eng1 = 1;
  int eng2 = 0;
  int eng3 = 1;
  int eng4 = 1;
  int eng1State = 0;
  int eng2State = 1;
  int eng3State = 0;
  int eng4State = 1;
  int *engStarter[] = {&eng1, &eng2,&eng3,&eng4};
  int *engStates[] = {&eng1State,&eng2State,&eng3State,&eng4State};
  int startSwitch = 2;
  const char* fpa[] = {"VS","FPA"};
  int vhfSel = 1;
  int *vhfCallTest[] = {&eng1,&eng2,&eng3};
  int *vhfActiveTest[] = {&eng1,&eng2,&eng3};
  int vol1 = 0.5 * 320;
  int vol2 = 0.75 * 320;
  int vol3 = 0.25 * 320;
  int *vhfVolumeTest[] = {&vol1,&vol2,&vol3};

  static abEngIgnit engines(x,y,&startSwitch,engStarter,engStates);
  //static switchRotary3M rotTest(100,200,&startSwitch,"APU",values012,swAnglesAPU,labelOnAutoOff,false);
  //static switchRotary3M rotTest2(60,200,&eng1,"APU",values012,swAnglesAPU,labelOnAutoOff,false);
  static bgOhPbM bgBatSwitch(9,146,&mgd,NULL,"BATT",labelOnOff,NULL,0);
  //static bgOhPbM bgExtPwrSwitch(67,146,&mgd,&mgd,labelOnOff,labelOnOff,1);
  static rndBtnMM buttonTest(200,50,&eng1,labelOnOff,modeColours);
  static rndBtnM buttonTest2(200,120,&eng1,"METR");

  static radioPanelControls radioPanel(150,30,&vhfSel,vhfCallTest,vhfActiveTest,vhfVolumeTest);

  if(draw){
    radioPanel.init();
    engines.initQ();
    //rotTest.init();
    //rotTest2.init();
    bgBatSwitch.init();
    buttonTest.init();
    buttonTest2.init();
    labelMDraw(50,30,"TFC",true,TFT_WHITE);
    draw = false;
  }
  
    radioPanel.run();
  engines.runQ();
    buttonTest.run();
    buttonTest.run();
    //rotTest.run();
    //rotTest2.run();
  startSwitch++;
  if(startSwitch > 2){
    startSwitch = 0;
  }
  delay(1000);
  
  //disp.drawRoundRect(48,120,54,35,3,OL_GREY);
  /*disp.fillRoundRect(50,122,50,31,3,BUTTON_GREY);
  disp.fillRoundRect(60,132,30,10,1,TFT_BLACK);
  disp.setTextDatum(7);disp.setTextColor(boeingAcntColour);
  disp.drawString("FLCH",75,117,2);
  
  disp.fillRoundRect(50+60,122,50,31,3,BUTTON_GREY);
  disp.fillRoundRect(60+60,132,30,10,1,boeingLtColour);
  disp.setTextDatum(7);disp.setTextColor(boeingAcntColour);
  disp.drawString("FLCH",75+60,117,2);*/

  
}
