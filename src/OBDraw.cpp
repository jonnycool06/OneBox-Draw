#include "drawDeps.h"
#include "enums.h"
#include "aircraftTypes.h"

int _callButtonTimer;
int _callButtonTimerPull = 1;
int _currentMillis;
int _buttonTimer;
int _buttonTimerPull = 1;
int _nullInt;
int _nullFloat;
int _nullBool;
int warnTime;

int boeingBtnColour;
int boeingLtColour;
int boeingAcntColour;
int boeingOffColour;

int obButtonColour;
int obLightColour;
int obAccentColour;
int obOffColour;

//OBDraw(){
//}

void drawBegin(){
}

void drawLoop(){
  _currentMillis = millis();
}

//UTILITIES

  void labelMDraw(int x, int y, const char* label, bool box, int colour){
    disp.setTextDatum(1);disp.setTextColor(colour);
    if(box){
      disp.drawRect(x-29,y-4,58,24,TFT_WHITE);
    }
    disp.drawString(label,x,y,2);
  }

  void knobInd(int _a,int _b,int _x, int _y){ //a=1left/2right, b=1 inside/2 outside/3 press/4 longpress, c=x, d=y
    switch(_a){
      case 1:
        if(_b==1){
          disp.fillCircle(_x,_y,6,TFT_WHITE);
          disp.fillTriangle(_x-4,_y,_x-1,_y+3,_x-1,_y-3,TFT_BLACK);
        } 
        if(_b==2){
          disp.drawCircle(_x,_y,6,TFT_WHITE);
          disp.fillTriangle(_x-4,_y,_x-1,_y+3,_x-1,_y-3,TFT_WHITE);
        }
        if(_b==3){
          disp.fillTriangle(_x-4,_y,_x+4,_y+5,_x+4,_y-5,TFT_WHITE);
        }
        if(_b==4){
          disp.fillTriangle(_x-6,_y,_x+2,_y+5,_x+2,_y-5,TFT_WHITE);
          //disp.fillCircle(_x,_y,2,TFT_BLACK);
          disp.drawRect(_x+5,_y-5,2,11,TFT_WHITE);
        }
      break;
      case 2:
        if(_b==1){
          disp.fillCircle(_x,_y,6,TFT_WHITE);
          disp.fillTriangle(_x+4,_y,_x+1,_y+3,_x+1,_y-3,TFT_BLACK);
        } 
        if(_b==2) {
          disp.drawCircle(_x,_y,6,TFT_WHITE);
          disp.fillTriangle(_x+4,_y,_x+1,_y+3,_x+1,_y-3,TFT_WHITE);
        }
        if(_b==3){
          disp.fillTriangle(_x+4,_y,_x-4,_y+5,_x-4,_y-5,TFT_WHITE);
        }
        if(_b==4){
          disp.fillTriangle(_x+4,_y,_x-4,_y+5,_x-4,_y-5,TFT_WHITE);
          //disp.fillCircle(_x,_y,2,TFT_BLACK);
          disp.drawRect(_x-8,_y-5,2,11,TFT_WHITE);
        }
      break;
      default:
        if(_b==1){
          disp.fillCircle(_x,_y,6,TFT_RED);
          disp.fillTriangle(_x+4,_y,_x+1,_y+3,_x+1,_y-3,TFT_RED);
        } 
        if(_b==2) {
          disp.drawCircle(_x,_y,6,TFT_RED);
          disp.fillTriangle(_x+4,_y,_x+1,_y+3,_x+1,_y-3,TFT_RED);
        }
        if(_b==3){
          disp.fillTriangle(_x+4,_y,_x-4,_y+5,_x-4,_y-5,TFT_RED);
        }
        if(_b==4){
          disp.fillTriangle(_x+4,_y,_x-4,_y+5,_x-4,_y-5,TFT_RED);
          //disp.fillCircle(_x,_y,2,TFT_BLACK);
          disp.drawRect(_x-8,_y-5,2,11,TFT_RED);
        }
      break;
    }
  }

  void knobPressInd(int _a, int _b, int _x, int _y){ //A1 LEFT B1 SHORT3
    switch(_a){
      case 1:
        if(_b==2){
          disp.fillRect(_x+6,_y-5,2,11,TFT_WHITE);
        }
        disp.fillTriangle(_x-4,_y,_x+3,_y+5,_x+3,_y-5,TFT_WHITE);
      break;
      case 2:
        if(_b==2){
          disp.fillRect(_x-8,_y-5,2,11,TFT_WHITE);
        }
        disp.fillTriangle(_x-4,_y+5,_x-4,_y-5,_x+3,_y,TFT_WHITE);
      break;
    }
  }

  void switchRotaryInit(int _x, int _y, int *_a, const char* label, bool box){
    switchRotaryDraw(_x,_y,_a);
    if(box){
        switchRotaryLabel(_x,_y,label,true);
      } else {
        switchRotaryLabel(_x,_y,label,false);
      }
  }

  void switchRotary(int _x, int _y, int *_a, int *_aOld, const char* label, bool box){
    if(*_aOld != *_a){
      switchRotaryDraw(_x,_y,_a);
      if(box == true){
        switchRotaryLabel(_x,_y,label,true);
      } else {
        switchRotaryLabel(_x,_y,label,false);
      }
      *_aOld = *_a;
    }
  }

  void switchRotaryDraw(int _x, int _y, int *_a){
    disp.setPivot(_x,_y);
    disp.fillCircle(_x,_y,13,TFT_BLACK);
    rotarySprite.setPivot(15,15);
    rotarySprite.fillCircle(15,6,1,TFT_ORANGE);
    rotarySprite.drawLine(15,6,15,15,TFT_ORANGE);
    rotarySprite.pushRotated(*_a);
    disp.drawSmoothCircle(_x,_y,15,TFT_WHITE,TFT_BLACK);
  }

  void switchRotaryLabel(int _x, int _y, const char *label, bool box){
    disp.setTextDatum(1);disp.setTextColor(TFT_WHITE);
    disp.fillRect(_x-17,_y+26,33,18,TFT_BLACK);
    if(box){
      disp.drawRect(_x-20,_y+27,37,20,TFT_WHITE);
    }
    disp.drawString(label,_x,_y+30,2);
  }

  switchRotary2::switchRotary2(int _x, int _y, int *_val, int *_a, const char **_label, bool _box){
    x = _x;
    y = _y;
    val = _val;
    a = _a;
    label = _label;
    box = _box;
  }

  switchRotary2::switchRotary2(int _x, int _y){
    x = _x;
    y = _y;
  }
  
  void switchRotary2::init(){ //int *_a, const char *_label, bool _box
    draw();
    drawLabel();
    if(box){
      disp.drawRect(x-23,y+22,46,18,TFT_WHITE);
    }
  }

  void switchRotary2::init(int *_val, int _a[], const char **_label, bool _box){ //int *_a, const char *_label, bool _box
    val = _val;
    a = _a;
    label = _label;
    box = _box;
    draw();
    drawLabel();
    if(box){
      disp.drawRect(x-23,y+22,46,18,TFT_WHITE);
    }
  }
  
  void switchRotary2::run(){
    if(valOld != *val){
      draw();
      drawLabel();
      valOld = *val;
    }
  }
  
  void switchRotary2::draw(){
    disp.setPivot(x,y);
    disp.fillCircle(x,y,13,TFT_BLACK);
    rotarySprite.setPivot(15,15);
    rotarySprite.fillCircle(15,6,1,TFT_ORANGE);
    rotarySprite.drawLine(15,6,15,15,TFT_ORANGE);
    rotarySprite.pushRotated(a[*val]);
    disp.drawSmoothCircle(x,y,15,TFT_WHITE,TFT_BLACK);
  }

  void switchRotary2::drawLabel(){
    disp.setTextDatum(1);disp.setTextColor(TFT_BLACK); //set black and erase old text
    disp.drawString(label[valOld],x,y+23,2);
    disp.setTextColor(TFT_WHITE); //set white and draw new text
    disp.drawString(label[*val],x,y+23,2);
    //disp.fillRect(x-17,y+23,33,23,TFT_BLACK);
    //const char labelPrint = label[*val];
  }

  void switchRotary2::updateCoor(int _x, int _y){
    x = _x;
    y = _y;
  }

  void switchRotary2::test(int x, int y, int z){
    Serial.println(x);
    Serial.println(y);
    Serial.println(z);
  }

  switchRotary3L::switchRotary3L(int _x, int _y,int* _val,const char* _mainLabel,int* _vals,int* _angles,const char **_label, bool _box){
    x = _x;
    y = _y;
    val = _val;
    mainLabel = _mainLabel;
    vals = _vals;
    angles = _angles;
    label = _label;
    box = _box;
  }

  void switchRotary3L::init(){
    draw(1);
    drawMainLabel();
    drawLabel();
    valOld = *val;
    if(box){
      disp.drawRect(x-20,y+22,40,16,TFT_WHITE);
    }
  }
  
  void switchRotary3L::init(int _x, int _y,int* _val,const char* _mainLabel,int* _vals,int* _angles,const char **_label, bool _box){
    x = _x;
    y = _y;
    val = _val;
    mainLabel = _mainLabel;
    vals = _vals;
    angles = _angles;
    label = _label;
    box = _box;
    draw(1);
    drawMainLabel();
    drawLabel();
    valOld = *val;
    if(box){
      disp.drawRect(x-20,y+22,40,16,TFT_WHITE);
    }
  }
  
  void switchRotary3L::updateCoor(int x, int y){
    x = this->x;
    y = this->y;
  }

  void switchRotary3L::run(){
    if(valOld != *val){
      draw(0);
      draw(1);
      drawLabel();
      valOld = *val;
    }
  }

  void switchRotary3L::draw(int draw){
    int colour;
    int angle;
    if(draw == 0){
      colour = TFT_BLACK;
      angle = valOld;
    } else {
      colour = OL_GREY;
      angle = *val;
    }
    disp.setPivot(x,y);
    rotarySpriteL.createSprite(30,30);
      rotarySpriteL.setPivot(15,15);
    rotarySpriteL.fillSmoothCircle(15,24,2,colour);
      rotarySpriteL.drawLine(8,4,8,26,colour);
      //rotarySpriteL.drawLine(9,3,9,27,colour);
      //rotarySpriteL.drawLine(21,1,21,29,colour);
      rotarySpriteL.drawLine(22,2,22,28,colour);
    rotarySpriteL.pushRotated(angles[angle] - 180,TFT_TRANSPARENT);
    disp.drawCircle(x,y,15,colour);
  }

  void switchRotary3L::drawLabel(){
    disp.setTextDatum(1);disp.setFreeFont(A1); //set black and erase old text
    disp.setTextColor(TFT_BLACK);
    disp.drawString(label[valOld],x,y+26);
    disp.setTextColor(TFT_WHITE); //set white and draw new text
    disp.drawString(label[*val],x,y+26);
  }

  void switchRotary3L::drawMainLabel(){
    disp.setTextDatum(1); //set black and erase old text
    disp.setTextColor(TFT_WHITE); //set white and draw new text
    disp.drawString(mainLabel,x,y-34,2);
  }

  switchRotary3M::switchRotary3M(int _x, int _y,int* _val,const char* _mainLabel,int* _vals,int* _angles,const char **_label, bool _box){
    x = _x;
    y = _y;
    val = _val;
    vals = _vals;
    mainLabel = _mainLabel;
    angles = _angles;
    label = _label;
    box = _box;
  }

  void switchRotary3M::init(){
    draw(1);
    drawMainLabel();
    drawLabel();
    valOld = *val;
    if(box){
      disp.drawRect(x-20,y+22,40,16,TFT_WHITE);
    }
  }
  
  void switchRotary3M::init(int _x, int _y,int* _val,const char* _mainLabel,int* _vals,int* _angles,const char **_label, bool _box){
    x = _x;
    y = _y;
    val = _val;
    vals = _vals;
    mainLabel = _mainLabel;
    angles = _angles;
    label = _label;
    box = _box;
    draw(1);
    drawLabel();
    valOld = *val;
    if(box){
      disp.drawRect(x-20,y+22,40,16,TFT_WHITE);
    }
  }

  void switchRotary3M::updateCoor(int x, int y){
    x = this->x;
    y = this->y;
  }

  void switchRotary3M::run(){
    if(valOld != *val){
      draw(0);
      draw(1);
      drawLabel();
      valOld = *val;
    }
  }

  void switchRotary3M::draw(int draw){
    int colour;
    int angle;
    if(draw == 0){
      colour = TFT_BLACK;
      angle = valOld;
    } else {
      colour = OL_GREY;
      angle = *val;
    }
    disp.setPivot(x,y);
    rotarySpriteM.createSprite(30,30);
      rotarySpriteM.setPivot(15,15);
    rotarySpriteM.drawPixel(15,22,TFT_WHITE);
      rotarySpriteM.drawLine(11,23,11,7,colour);
      rotarySpriteM.drawLine(19,23,19,7,colour);
    rotarySpriteM.pushRotated(angles[angle] - 180,TFT_TRANSPARENT);
    disp.drawCircle(x,y,10,TFT_WHITE);
  }

  void switchRotary3M::drawLabel(){
    disp.setTextDatum(1);disp.setFreeFont(A1); //set black and erase old text
    disp.setTextColor(TFT_BLACK);
    disp.drawString(label[valOld],x,y+26);
    disp.setTextColor(TFT_WHITE); //set white and draw new text
    disp.drawString(label[*val],x,y+26);
  }

  void switchRotary3M::drawMainLabel(){
    disp.setTextDatum(1); //set black and erase old text
    disp.setTextColor(TFT_WHITE); //set white and draw new text
    disp.drawString(mainLabel,x,y-30,2);
  }

  void switchRotarySInit(int _x, int _y, int *_a){
    switchRotarySDraw(_x,_y,_a);
  }

  void switchRotaryS(int _x, int _y, int *_a, int *_aOld){
    if(*_aOld != *_a){
      switchRotarySDraw(_x,_y,_a);
      *_aOld = *_a;
    }
  }

  void switchRotarySDraw(int _x, int _y, int *_a){
    disp.setPivot(_x,_y);
    //disp.fillCircle(0,0,8,TFT_BLACK);
    rotarySpriteS.setPivot(10,10);
    rotarySpriteS.fillCircle(10,4,1,TFT_ORANGE);
    rotarySpriteS.pushRotated(*_a);
    disp.drawSmoothCircle(_x,_y,10,TFT_WHITE,TFT_BLACK);
  }
  
  void potInit(int _x, int _y, int *_a){
    potDraw(_x,_y,_a);
    disp.drawSmoothCircle(_x,_y,15,TFT_WHITE, TFT_BLACK);
  }

  void pot(int _x, int _y, int *_a, int *_aOld){
    if(*_aOld != *_a){
      potDraw(_x,_y,_a);
      *_aOld = *_a;
    }
  }

  void potDraw(int _x, int _y, int *_a){
    int val = *_a;
    disp.drawSmoothArc(_x,_y,12,9,0,360,COLOUR_GREY,TFT_BLACK,false);
    disp.drawSmoothArc(_x, _y, 12, 9, 40, val, TFT_WHITE, TFT_BLACK, true);
  }

  knob::knob(int x,int y,int *angle){
    this->x = x;
    this->y = y;
    this->angle = angle;
  }

  void knob::init(){
    potDraw(x,y,angle);
    disp.drawSmoothCircle(x,y,15,TFT_WHITE, TFT_BLACK);
  }

  void knob::init(int x,int y,int *angle){
    this->x = x;
    this->y = y;
    this->angle = angle;
    potDraw(x,y,angle);
    disp.drawSmoothCircle(x,y,15,TFT_WHITE, TFT_BLACK);
  }

  void knob::run(){
    if(angleOld != *angle){
      potDraw(x,y,angle);
      angleOld = *angle;
    }
  }

  void knob::draw(){
    int val = *angle;
    disp.drawSmoothArc(x,y,12,9,0,360,COLOUR_GREY,TFT_BLACK,false);
    disp.drawSmoothArc(x,y,12,9,40,val,obAccentColour,TFT_BLACK,true);
  }

  void drawTouchBracket(int a, int b, int c, int d,int e){
    disp.drawRect(a,b,c,d,COLOUR_GREY);
      disp.drawLine(a+e,b,a+c-e,b,TFT_BLACK);//horizontal top
      disp.drawLine(a+e,b+d-1,a+c-e,b+d-1,TFT_BLACK);//horizontal bottom
      disp.drawLine(a,b+e,a,b+d-e,TFT_BLACK);//vert left
      disp.drawLine(a+c-1,b+e,a+c-1,b+d-e,TFT_BLACK);
  }

  void indicatorGreenInit(int x, int y, int val){
    if(val){
      disp.fillCircle(x,y,3,TFT_GREEN);
    } else {
      disp.fillCircle(x,y,3,COLOUR_GREY);
    }
  }

  void indicatorGreen(int x, int y, int *val, int *valOld){
    if(*valOld != *val){
      if(*val){
        disp.fillCircle(x,y,3,TFT_GREEN);
      } else {
        disp.fillCircle(x,y,3,COLOUR_GREY);
      }
      *valOld = *val;
    }
  }

  void modeSwiper(int mode, int page){
    static int modeOld;
    static int pageOld;
    static int modeTimer;
    if(modeOld != mode){
      modeTimer = _currentMillis;
      modeSwiperDraw(mode);
      pageSwiperDraw(page);
      modeOld = mode;
    }
    if(pageOld != page){     
      static int modeTimer; 
      pageSwiperDraw(page);
      pageOld = page;
    }
    if(_currentMillis - modeTimer > 2000 && _currentMillis - modeTimer < 2010){
      modeSwiperClear();
    }
  }

  void pageSwiperDraw(int page){
    switch(page){
    case -1:
      disp.fillRect(122,21,36,1,TFT_BLACK);
      disp.fillRect(162,21,36,1,TFT_BLACK);
    break;
      case 0:
        disp.fillRect(122,21,36,1,TFT_WHITE);
        disp.fillRect(162,21,36,1,TFT_BLACK);
      break;
      case 1:
        disp.fillRect(122,21,36,1,TFT_BLACK);
        disp.fillRect(162,21,36,1,TFT_WHITE);
      break;
      default:
        disp.fillRect(122,21,36,1,TFT_RED);
        disp.fillRect(162,21,36,1,TFT_RED);
      break;
    }
  }

  void modeSwiperDraw(int mode){
    //_modeSwipe->fillRoundRect(13,0,60,10,5,TFT_BLACK);
    //_modeSwipe->drawRoundRect(13,0,60,20,5,TFT_WHITE);
    disp.fillRoundRect(55,235,210,10,5,TFT_BLACK);
    disp.drawRoundRect(55,235,210,10,5,TFT_DARKGREY);
    switch(mode){
      case 1:
        disp.fillRect(65,239,30,10,TFT_DARKGREY);
      break;
      case 2:
        disp.fillRect(105,239,30,10,TFT_DARKGREY);
      break;
      case 3:
        disp.fillRect(145,239,30,10,TFT_DARKGREY);
      break;
      case 4:
        disp.fillRect(185,239,30,10,TFT_DARKGREY);
      break;
      case 5:
      disp.fillRect(225,239,30,10,TFT_DARKGREY);
      break;
      default:
      break;
    }
  }

  void modeSwiperClear(){
    disp.fillRoundRect(55,235,210,10,5,TFT_BLACK);
    disp.fillRect(120,21,80,2,TFT_BLACK);
  }

  modeSwipe::modeSwipe(int* mode){
    mode = this->mode;
  }

  void modeSwipe::updatePageVar(int* pageVal){
    page = pageVal;
  }

  void modeSwipe::updatePageActive(bool pageActive){
    pageActive = this->pageActive;
  }

  void modeSwipe::run(){
    static int modeTimer;
    if(modeOld != *mode){
      modeTimer = _currentMillis;
      draw();
      pageDraw();
      modeOld = *mode;
    }
    if(pageActive){
      if(pageOld != *page){
        pageDraw();
        pageOld = *page;
      }
    }
    if(_currentMillis - modeTimer > 2000 && _currentMillis - modeTimer < 2010){
      modeSwiperClear();
    }
  }

  void modeSwipe::pageDraw(){
    switch(*page){
    case -1:
      disp.fillRect(122,21,36,1,TFT_BLACK);
      disp.fillRect(162,21,36,1,TFT_BLACK);
    break;
      case 0:
        disp.fillRect(122,21,36,1,TFT_WHITE);
        disp.fillRect(162,21,36,1,TFT_BLACK);
      break;
      case 1:
        disp.fillRect(122,21,36,1,TFT_BLACK);
        disp.fillRect(162,21,36,1,TFT_WHITE);
      break;
      default:
        disp.fillRect(122,21,36,1,TFT_RED);
        disp.fillRect(162,21,36,1,TFT_RED);
      break;
    }
  }

  void modeSwipe::draw(){
    //_modeSwipe->fillRoundRect(13,0,60,10,5,TFT_BLACK);
    //_modeSwipe->drawRoundRect(13,0,60,20,5,TFT_WHITE);
    disp.fillRoundRect(55,235,210,10,5,TFT_BLACK);
    disp.drawRoundRect(55,235,210,10,5,TFT_DARKGREY);
    switch(*mode){
      case 1:
        disp.fillRect(65,239,30,10,TFT_DARKGREY);
      break;
      case 2:
        disp.fillRect(105,239,30,10,TFT_DARKGREY);
      break;
      case 3:
        disp.fillRect(145,239,30,10,TFT_DARKGREY);
      break;
      case 4:
        disp.fillRect(185,239,30,10,TFT_DARKGREY);
      break;
      case 5:
      disp.fillRect(225,239,30,10,TFT_DARKGREY);
      break;
      default:
      break;
    }
  }

  void modeSwipe::clear(){

  }

//AIRBUS OVERHEAD SWITCH LARGE

  /*AIRBUS OVERHEAD BUTTON SWITCH LARGE
  _label: button label, _label2: small text inside button eg."ON"3
  _msg: button upper half text eg. "FAULT"
  _btnColour: 0 = white when off, grey when on, 1 = grey when off blue when on
  _msgType: 0 = green when active (apu available), 1 = orange when active (error msgs)
  */
  abOhSwL::abOhSwL(int _x, int _y, const char* _label, const char* _label2, const char* _msg, int _btnColour, int _msgType, bool _bracket){ //msgType 0 = green 1 = orange, btncolour 0 = white 1 = blue
    x = _x;
    y = _y;
    label = _label;
    label2 = _label2;
    msg = _msg;
    bracket = _bracket;
    btnColour = _btnColour;
    msgType = _msgType;
  }

  abOhSwL::abOhSwL(int _x, int _y, int *_val,const char* _label, const char* _label2, int *_msgVal, const char* _msg, int _btnColour, int _msgType, bool _bracket){ //msgType 0 = green 1 = orange, btncolour 0 = white 1 = blue
    x = _x;
    y = _y;
    val = _val;
    msgVal = _msgVal;
    label = _label;
    label2 = _label2;
    msg = _msg;
    bracket = _bracket;
    btnColour = _btnColour;
    msgType = _msgType;
  }

  void abOhSwL::init(int *_val, int *_msgVal){
    val = _val;
    msgVal = _msgVal;
    disp.setTextDatum(7);disp.setTextColor(TFT_WHITE);
    disp.drawString(label,x+27,y+73,2);
    if(bracket == true){
      drawTouchBracket(x-5,y-5,65,80,15);
    }
    drawBtn();
    drawMsg();
  }
  
  void abOhSwL::init(){
    disp.setTextDatum(7);disp.setTextColor(TFT_WHITE);
    disp.drawString(label,x+27,y+73,2);
    if(bracket == true){
      drawTouchBracket(x-5,y-5,65,80,15);
    }
    drawBtn();
    drawMsg();
  }

  void abOhSwL::run(){
    if(valOld != *val){
      drawBtn();
      valOld = *val;
    }
    if(msgValOld != *msgVal){
      drawMsg();
      msgValOld = *msgVal;
    }
  }

  void abOhSwL::drawBtn(){
    disp.setTextDatum(7);
    if(btnColour == 0){
      switch(*val){
        case 0:
            disp.setTextColor(TFT_WHITE);
            disp.drawRect(x,y,55,55,TFT_WHITE);
            disp.drawRect(x+5,y+32,45,16,TFT_WHITE);
            disp.drawString(label2,x+27,y+48,2);
        break;
        case 1:
            disp.setTextColor(COLOUR_GREY);
            disp.drawRect(x,y,55,55,COLOUR_GREY);
            disp.drawRect(x+5,y+32,45,16,COLOUR_GREY);
            disp.drawString(label2,x+27,y+48,2);
        break;
        default:
            disp.setTextColor(COLOUR_GREY);
            disp.drawRect(x,y,55,55,COLOUR_GREY);
            disp.drawRect(x+5,y+32,45,16,COLOUR_GREY);
            disp.drawString("ERR",x+27,y+48,2);
        break;
      }
    }
    if(btnColour == 1){
      switch(*val){
        case 0:
            disp.setTextColor(COLOUR_GREY);
            disp.drawRect(x,y,55,55,COLOUR_GREY);
            disp.drawRect(x+5,y+32,45,16,COLOUR_GREY);
            disp.drawString(label2,x+27,y+48,2);
        break;
        case 1:
            disp.setTextColor(TFT_CYAN);
            disp.drawRect(x,y,55,55,TFT_CYAN);
            disp.drawRect(x+5,y+32,45,16,TFT_CYAN);
            disp.drawString(label2,x+27,y+48,2);
        break;
        default:
            disp.setTextColor(TFT_CYAN);
            disp.drawRect(x,y,55,55,TFT_CYAN);
            disp.drawRect(x+5,y+32,45,16,TFT_CYAN);
            disp.drawString("ERR",x+27,y+48,2);
        break;
      }
    }
  }

  void abOhSwL::drawMsg(){
    int colour;
    if(msgType == 0){
      colour = TFT_GREEN;
    } else {
      colour = TFT_ORANGE;
    }
    switch(*msgVal){
      case 0:
        disp.setTextColor(TFT_BLACK);
        disp.drawString(msg,x+27,y+24,2);
      break;
      case 1:
        disp.setTextColor(colour);
        disp.drawString(msg,x+27,y+24,2);
      break;
      default:
        disp.setTextColor(colour);
        disp.drawString("ERR",x+27,y+24,2);
      break;
    }
  }

  //AIRBUS OVERHEAD SWITCH Medium

  /*AIRBUS OVERHEAD BUTTON SWITCH Medium
  _label: button label, _label2: small text inside button eg."ON"3
  _msg: button upper half text eg. "FAULT"
  _btnColour: 0 = white when off, grey when on, 1 = grey when off blue when on
  _msgType: 0 = green when active (apu available), 1 = orange when active (error msgs)
  */
 abOhSwM::abOhSwM(int _x, int _y, const char* _label, const char* _label2, const char* _msg, int _btnColour, int _msgType){ //msgType 0 = green 1 = orange, btncolour 0 = white 1 = blue
  x = _x;
  y = _y;
  label = _label;
  label2 = _label2;
  msg = _msg;
  btnColour = _btnColour;
  msgType = _msgType;
}

void abOhSwM::init(int *_val, int *_msgVal){
  val = _val;
  msgVal = _msgVal;
  disp.setTextDatum(7);disp.setTextColor(TFT_WHITE);
  disp.drawString(label,x+20,y+59,2);
  draw();
}

void abOhSwM::run(){
  if(valOld != *val){
    draw();
    valOld = *val;
  }
  if(msgValOld != *msgVal){
    draw();
    msgValOld = *msgVal;
  }
}

void abOhSwM::draw(){
  disp.setTextDatum(7);disp.setFreeFont(A1);
  if(btnColour == 0){
    switch(*val){
      case 0:
        disp.setTextColor(TFT_WHITE);
        disp.drawRect(x,y,40,40,TFT_WHITE);
        disp.drawRect(x+4,y+20,32,15,TFT_WHITE);
        disp.drawString(label2,x+19,y+32);
      break;
      case 1:
        disp.setTextColor(COLOUR_GREY);
        disp.drawRect(x,y,40,40,COLOUR_GREY);
        disp.drawRect(x+4,y+20,32,15,COLOUR_GREY);
        disp.drawString(label2,x+19,y+32);
      break;
      default:
        disp.setTextColor(COLOUR_GREY);
        disp.drawRect(x,y,40,40,COLOUR_GREY);
        disp.drawRect(x+4,y+20,32,15,COLOUR_GREY);
        disp.drawString("ERR",x+19,y+32);
      break;
    }
  }
  if(btnColour == 1){
    switch(*val){
      case 0:
        disp.setTextColor(COLOUR_GREY);
        disp.drawRect(x,y,40,40,COLOUR_GREY);
        disp.drawRect(x+4,y+20,32,15,COLOUR_GREY);
        disp.drawString(label2,x+19,y+32);
      break;
      case 1:
        disp.setTextColor(TFT_CYAN);
        disp.drawRect(x,y,40,40,TFT_CYAN);
        disp.drawRect(x+4,y+20,32,15,TFT_CYAN);
        disp.drawString(label2,x+19,y+32);
      break;
      default:
        disp.setTextColor(TFT_CYAN);
        disp.drawRect(x,y,40,40,TFT_CYAN);
        disp.drawRect(x+4,y+20,32,15,TFT_CYAN);
        disp.drawString("ERR",x+19,y+32);
      break;
    }
  }
  disp.setTextDatum(7);disp.setFreeFont(A1);
  if(msgType = 0){
    disp.setTextDatum(7);
    switch(*msgVal){
      case 0:
        disp.setTextColor(TFT_BLACK);
        disp.drawString(msg,x+20,y+15);
      break;
      case 1:
        disp.setTextColor(TFT_GREEN);
        disp.drawString(msg,x+20,y+15);
      break;
      default:
        disp.setTextColor(TFT_GREEN);
        disp.drawString("ERR",x+20,y+15);
      break;
    }
  }
  if(msgType = 1){
    switch(*msgVal){
      case 0:
        disp.setTextColor(TFT_BLACK);
        disp.drawString(msg,x+20,y+15);
      break;
      case 1:
        disp.setTextColor(TFT_ORANGE);
        disp.drawString(msg,x+20,y+15);
      break;
      default:
        disp.setTextColor(TFT_ORANGE);
        disp.drawString("ERR",x+20,y+15);
      break;
    }
  }
}

  //AIRBUS OVERHEAD SWITCH Medium

  /*AIRBUS OVERHEAD BUTTON SWITCH Medium
  _label: button label, _label2: small text inside button eg."ON"3
  _msg: button upper half text eg. "FAULT"
  _btnColour: 0 = white when off, grey when on, 1 = grey when off blue when on
  _msgType: 0 = green when active (apu available), 1 = orange when active (error msgs)
  */
 abOhSwS::abOhSwS(int _x, int _y, const char* _label, const char* _label2, int _btnColour, int _msgType){ //msgType 0 = green 1 = orange, btncolour 0 = white 1 = blue
  x = _x;
  y = _y;
  label = _label;
  label2 = _label2;
  btnColour = _btnColour;
  msgType = _msgType;
}

void abOhSwS::init(int *_val, int *_msgVal){
  val = _val;
  msgVal = _msgVal;
  disp.setTextDatum(1);disp.setFreeFont(A1);disp.setTextColor(TFT_WHITE);
  disp.drawString(label,x+10,y+25,2);
  draw();
}

void abOhSwS::run(){
  if(valOld != *val){
    draw();
    valOld = *val;
  }
  if(msgValOld != *msgVal){
    draw();
    msgValOld = *msgVal;
  }
}

void abOhSwS::draw(){
  disp.setTextDatum(1);disp.setFreeFont(A1);
  if(btnColour == 0){
    switch(*val){
      case 0:
        disp.drawRect(x,y,20,20,TFT_WHITE);
        disp.setTextColor(TFT_WHITE);
        disp.drawString(label2,x+10,y+7);
      break;
      case 1:
        disp.drawRect(x,y,20,20,COLOUR_GREY);
        disp.setTextColor(COLOUR_GREY);
        disp.drawString(label2,x+10,y+7);
      break;
      default:
        disp.drawRect(x,y,20,20,COLOUR_GREY);
        disp.setTextColor(COLOUR_GREY);
        disp.drawString("ERR",x+10,y+7);
      break;
    }
  }
  if(btnColour == 1){
    switch(*val){
      case 0:
        disp.drawRect(x,y,20,20,COLOUR_GREY);
        disp.setTextColor(COLOUR_GREY);
        disp.drawString(label2,x+10,y+7);
      break;
      case 1:
        disp.drawRect(x,y,20,20,TFT_CYAN);
        disp.setTextColor(TFT_CYAN);
        disp.drawString(label2,x+10,y+7);
      break;
      default:
        disp.drawRect(x,y,20,20,TFT_CYAN);
        disp.setTextColor(TFT_RED);
        disp.drawString("ERR",x+10,y+7);
      break;
    }
  }
  disp.setTextDatum(7);disp.setFreeFont(A1);
  if(msgType = 0){
    disp.setTextDatum(7);
    switch(*msgVal){
      case 0:
        disp.fillRect(x+3,y+2,14,2,TFT_BLACK);
      break;
      case 1:
        disp.fillRect(x+3,y+2,14,2,TFT_GREEN);
      break;
      default:
        disp.fillRect(x+3,y+2,14,2,TFT_RED);
      break;
    }
  }
  if(msgType = 1){
    switch(*msgVal){
      case 0:
        disp.fillRect(x+3,y+2,14,2,TFT_BLACK);
      break;
      case 1:
        disp.fillRect(x+3,y+2,14,2,TFT_ORANGE);
      break;
      default:
        disp.fillRect(x+3,y+2,14,2,TFT_RED);
      break;
    }
  }
}

//AIRBUS PUSHBUTTON LARGE
  
  abPbL::abPbL(int _x, int _y, const char* _label, bool _bracket){
    x = _x;
    y = _y;
    label = _label;
    bracket = _bracket;
  } 

  void abPbL::init(int *_val){
    val = _val;
    disp.fillRoundRect(x,y,88,70,5,BUTTON_GREY);
    disp.setFreeFont(FF17);disp.setTextColor(TFT_WHITE);disp.setTextDatum(7);
    disp.drawString(label,x+44,y+55);  
    if(bracket == true){  
      drawTouchBracket(x-5,y-5,70,60,15);
    }
    draw();
  }

  void abPbL::run(){
    if(valOld != *val){
      draw();
      valOld = *val;
    }
  }

  void abPbL::draw(){
    switch(*val){
      case 0:
        disp.fillRect(x+12,y+10,60,2,TFT_BLACK);
        disp.fillRect(x+12,y+14,60,2,TFT_BLACK);
        disp.fillRect(x+12,y+18,60,2,TFT_BLACK);
      break;
      case 1:
        disp.fillRect(x+12,y+10,60,2,TFT_GREEN);
        disp.fillRect(x+12,y+14,60,2,TFT_GREEN);
        disp.fillRect(x+12,y+18,60,2,TFT_GREEN);
      break;
      default:
        disp.fillRect(x+12,y+10,60,2,TFT_RED);
        disp.fillRect(x+12,y+14,60,2,TFT_RED);
        disp.fillRect(x+12,y+18,60,2,TFT_RED);
      break;
    }
  }

//AIRBUS PUSHBUTTON MED

abPbM::abPbM(int _x, int _y, const char* _label){
  x = _x;
  y = _y;
  label = _label;
} 

void abPbM::init(int *_val){
  val = _val;
  disp.fillRoundRect(x,y,60,50,5,BUTTON_GREY);
  disp.setTextColor(TFT_WHITE);
  disp.setTextDatum(1);
  disp.drawString(label,x+30,y+25,2);
  draw();
}

void abPbM::run(){
  if(valOld != *val){
    draw();
    valOld = *val;
  }
}

void abPbM::draw(){
  switch(*val){
    case 0:
      disp.fillRect(x+7,y+8,44,2,TFT_BLACK);
      disp.fillRect(x+7,y+12,44,2,TFT_BLACK);
    break;
    case 1:
      disp.fillRect(x+7,y+8,44,2,TFT_GREEN);
      disp.fillRect(x+7,y+12,44,2,TFT_GREEN);
    break;
    default:
      disp.fillRect(x+7,y+8,44,2,TFT_RED);
      disp.fillRect(x+7,y+12,44,2,TFT_RED);
    break;
  }
}

//AIRBUS PUSHBUTTON SMALL
    
  abPbS::abPbS(int _x, int _y, const char* _label){
    x = _x;
    y = _y;
    label = _label;
  } 

  void abPbS::init(int x, int y, const char* label, int *val){
    this->x = x;
    this->y = y;
    this->label = label;
    this->val = val;
    disp.fillRoundRect(x,y,40,32,2,BUTTON_GREY);
    disp.setFreeFont(FF17);disp.setTextColor(TFT_WHITE);disp.setTextDatum(1);
    disp.setFreeFont(A1);
    disp.drawString(label,x+20,y+16);
    draw();
  }

  void abPbS::init(int *_val){
    val = _val;
    disp.fillRoundRect(x,y,40,32,2,BUTTON_GREY);
    disp.setFreeFont(FF17);disp.setTextColor(TFT_WHITE);disp.setTextDatum(1);
    disp.setFreeFont(A1);
    disp.drawString(label,x+20,y+16);
    draw();
  }

  void abPbS::run(){
    if(valOld != *val){
      draw();
      valOld = *val;
    }
  }

  void abPbS::draw(){
    switch(*val){
      case 0:
        disp.fillRect(x+5,y+4,30,2,TFT_BLACK);
        disp.fillRect(x+5,y+8,30,2,TFT_BLACK);
      break;
      case 1:
        disp.fillRect(x+5,y+4,30,2,TFT_GREEN);
        disp.fillRect(x+5,y+8,30,2,TFT_GREEN);
      break;
      default:
        disp.fillRect(x+5,y+4,30,2,TFT_RED);
        disp.fillRect(x+5,y+8,30,2,TFT_RED);
      break;
    }
  }

    bgMcp787PbM::bgMcp787PbM(int _x, int _y, int *_val, const char* _label){
      x = _x;
      y = _y;
      val = _val;
      label = _label;
    }

    void bgMcp787PbM::init(){
      draw();
    }

    void bgMcp787PbM::run(){
      if(valOld != *val){
        draw();
        valOld = *val;
      }
    }

    void bgMcp787PbM::draw(){
      int indColour;
      if(*val){
        indColour = boeingAcntColour;
      } else {
        indColour = boeingOffColour;
      }
      disp.fillRoundRect(x,y,50,31,3,boeingBtnColour);
      disp.fillRoundRect(x+10,y+10,30,10,1,indColour);
      disp.setTextDatum(7);disp.setTextColor(boeingAcntColour);
      disp.drawString(label,x+25,y-5,2);
    }

    bgMcp777PbM::bgMcp777PbM(int _x, int _y, int *_val, const char* _label){
      x = _x;
      y = _y;
      val = _val;
      label = _label;
    }

    void bgMcp777PbM::init(){
      draw();
    }

    void bgMcp777PbM::run(){
      if(valOld != *val){
        draw();
        valOld = *val;
      }
    }

    void bgMcp777PbM::draw(){
      int indColour;
      if(*val){
        indColour = boeingAcntColour;
      } else {
        indColour = boeingOffColour;
      }
      disp.fillRoundRect(x,y,54,50,3,boeingBtnColour);
      disp.fillRoundRect(x+8,y+30,37,10,1,indColour);
      disp.setTextDatum(1);disp.setTextColor(boeingAcntColour);
      disp.drawString(label,x+27,y+5,2);
    }

  bgOhPbM::bgOhPbM(int _x, int _y, int *_val, int *_warnVal, const char* _label, const char** _labels, const char* _warnLabel, int _warnType){
    x = _x;
    y = _y;
    val = _val;
    warnVal = _warnVal;
    label = _label;
    labels = _labels;
    warnLabel = _warnLabel;
    warnType = _warnType;
    warn = 1;
  }

  void bgOhPbM::init(){
    valOld = *val;
    if(val != NULL){
      safe = true;
      draw();
      if(warnVal != NULL && warnLabel != NULL){
        warnValOld = *warnVal;
        drawWarn();
      }
    } else {
      safe = false;
    }
    drawLabel();
  }
  
  void bgOhPbM::run(){
    if(safe){
      if(valOld != *val){
        draw();
        valOld = *val;
      }
      if(warnVal != NULL && warnLabel != NULL){
        if(warnValOld != *warnVal){
          drawWarn();
          warnValOld = *warnVal;
        }
      }
    }
  }
  
  void bgOhPbM::draw(){
    disp.drawRoundRect(x-2,y-2,34,39,6,boeingAcntColour);
    disp.fillRoundRect(x,y,30,35,4,boeingBtnColour);
    if(warnVal == NULL && acType == ac787){
      disp.drawLine(x+5,y+26,x+23,y+26,boeingAcntColour);
      disp.drawLine(x+5,y+27,x+23,y+27,boeingAcntColour);
    }
    disp.setTextDatum(1);disp.setFreeFont(A1);
    disp.setTextColor(boeingBtnColour);disp.drawString(labels[valOld],x+14,y+9);
    disp.setTextColor(boeingAcntColour);disp.drawString(labels[*val],x+14,y+9);
    if(acType == ac747 && *val == 1){
      disp.drawCircle(x+14,y+12,9,boeingAcntColour);
    } else {
      disp.drawCircle(x+14,y+12,9,boeingBtnColour);
    }
  }

  void bgOhPbM::drawWarn(){
    int colour;
    if(warnType == 0){
      colour = TFT_ORANGE;
    } else {
      colour = boeingAcntColour;
    }
    disp.setTextColor(boeingBtnColour);
    disp.drawString(warnLabel,x+14,y+21);
    disp.setTextColor(TFT_ORANGE);
    disp.drawString(warnLabel,x+14,y+21);
  }

  void bgOhPbM::drawLabel(){
    disp.setTextColor(TFT_WHITE);disp.setTextDatum(1);
    disp.drawString(label,x+14,y-22,2);
  }

  /*void abPbS(int _x, int _y, const char* _label, int *_a){
    disp.fillRoundRect(_x,_y,40,32,2,BUTTON_GREY);
    disp.setFreeFont(FF17);disp.setTextColor(TFT_WHITE);disp.setTextDatum(1);
    disp.setFreeFont(A1);
    disp.drawString(_label,_x+20,_y+16);
    abPbSDraw(_x,_y,_a);
  }

  void abPbS(int _x, int _y, int *_a, int *_aOld){
    if(*_aOld != *_a){
        abPbSDraw(_x,_y,_a);
      *_aOld = *_a;
    }
  }

  void abPbSDraw(int _x, int _y, int *_a){
    switch(*_a){
      case 0:
        disp.fillRect(_x+5,_y+4,30,2,TFT_BLACK);
        disp.fillRect(_x+5,_y+8,30,2,TFT_BLACK);
      break;
      case 1:
        disp.fillRect(_x+5,_y+4,30,2,TFT_GREEN);
        disp.fillRect(_x+5,_y+8,30,2,TFT_GREEN);
      break;
    }
  }*/

  abEfisPb2::abEfisPb2(int _x,int _y,const char* _label, int *_val){
    x = _x;
    y = _y;
    label = _label;
    val = _val;
  }

  void abEfisPb2::init(){
    draw();
    valOld = *val;
  }

  void abEfisPb2::run(){
    if(valOld != *val){
      draw();
      valOld = *val;
    }
  }

  void abEfisPb2::draw(){
    disp.fillRoundRect(x,y,60,50,5,BUTTON_GREY);
    disp.setTextColor(TFT_WHITE); disp.setTextDatum(1);
    if(*val == 0){
      disp.fillRect(x+7,y+8,44,2,TFT_BLACK);
      disp.fillRect(x+7,y+12,44,2,TFT_BLACK);
    } else {
      disp.fillRect(x+7,y+8,44,2,TFT_GREEN);
      disp.fillRect(x+7,y+12,44,2,TFT_GREEN);
    }
    disp.drawString(labelName[*val],x+30,y+25,2);
  }

  void abEfisPbInit(int _x, int _y, const char* label, int *_a, const char* n, const char* i, const char* ii, const char* iii, const char* iv, const char* v){
    int old = 999;
    abEfisPb(_x,_y,_a,&old,n,i,ii,iii,iv,v);
  }

  void abEfisPb(int _x, int _y, int *_a, int *_aOld, const char* n, const char* i, const char* ii, const char* iii, const char* iv, const char* v){
    const char* label;
    if(*_aOld != *_a){
      switch(*_a){
        case 0:
          label = n;
        break;
        case 1:
          label = i;
        break;
        case 2:
          label = ii;
        break;
        case 4:
          label = iii;
        break;
        case 8:
          label = iv;
        break;
        case 16:
          label = v;
        break;
        default:
          label = "ERR";
        break;
      }
      abEfisPbDraw(_x,_y,_a,label);
    *_aOld = *_a;
    }
  }

  void abEfisPbDraw(int _x, int _y, int *_a, const char* label){
    disp.fillRoundRect(_x,_y,60,50,5,BUTTON_GREY);
    disp.setTextColor(TFT_WHITE); disp.setTextDatum(1);
    if(*_a == 0){
      disp.fillRect(_x+7,_y+8,44,2,TFT_BLACK);
      disp.fillRect(_x+7,_y+12,44,2,TFT_BLACK);
    } else {
      disp.fillRect(_x+7,_y+8,44,2,TFT_GREEN);
      disp.fillRect(_x+7,_y+12,44,2,TFT_GREEN);
    }
    disp.drawString(label,_x+30,_y+25,2);
  }
  
  void abEcamPbInit(int _x, int _y, const char* label, int *_a, const char* ni, const char* n, const char* i, const char* ii, const char* iii, const char* iv, const char* v, const char* vi, const char* vii, const char* viii, const char* ix, const char* x){
    int old = 999;
    abEcamPb(_x,_y,_a,&old,ni,n,i,ii,iii,iv,v,vi,vii,viii,ix,x);
  }

  void abEcamPb(int _x, int _y, int *_a, int *_aOld, const char* ni, const char* n, const char* i, const char* ii, const char* iii, const char* iv, const char* v, const char* vi, const char* vii, const char* viii, const char* ix, const char* x){
    const char* label;
    if(*_aOld != *_a){
      switch(*_a){
        case -1:
          label = ni;
        break;
        case 0:
          label = n;
        break;
        case 1:
          label = i;
        break;
        case 2:
          label = ii;
        break;
        case 3:
          label = iii;
        break;
        case 4:
          label = iv;
        break;
        case 5:
          label = v;
        break;
        case 6:
          label = vi;
        break;
        case 7:
          label = vii;
        break;
        case 8:
          label = viii;
        break;
        case 9:
          label = ix;
        break;
        case 10:
          label = x;
        break;
        default:
          label = "ERR";
        break;
      }
      abEcamPbDraw(_x,_y,_a,label);
    *_aOld = *_a;
    }
  }

  void abEcamPbDraw(int _x, int _y, int *_a, const char* label){
    disp.fillRoundRect(_x,_y,60,50,5,BUTTON_GREY);
    disp.setTextColor(TFT_WHITE); disp.setTextDatum(1);
    if(*_a == -1){
      disp.fillRect(_x+7,_y+8,44,2,TFT_BLACK);
      disp.fillRect(_x+7,_y+12,44,2,TFT_BLACK);
    } else {
      disp.fillRect(_x+7,_y+8,44,2,TFT_GREEN);
      disp.fillRect(_x+7,_y+12,44,2,TFT_GREEN);
    }
    disp.drawString(label,_x+30,_y+25,2);
  }

  abEcamPbA380::abEcamPbA380(int _x, int _y, const char* _label){
    x = _x;
    y = _y;
    label = _label;
  }

  void abEcamPbA380::init(int *_val){
    draw(_val);
    disp.drawString(label,x+30,y+55,2);
  }

  void abEcamPbA380::run(int *_val){
    if(valOld != *_val){
      draw(_val);
      valOld = *_val;
    }
  }

  void abEcamPbA380::draw(int *_val){
    switch(*_val){
      case -1:
        label2 = "";
      break;
      case 0:
        label2 = "ENG";
      break;
      case 1:
        label2 = "APU";
      break;
      case 2:
        label2 = "BLD";
      break;
      case 3:
        label2 = "COND";
      break;
      case 4:
        label2 = "PRES";
      break;
      case 5:
        label2 = "DOOR";
      break;
      case 6:
        label2 = "ELAC";
      break;
      case 7:
        label2 = "ELDC";
      break;
      case 8:
        label2 = "FUEL";
      break;
      case 9:
        label2 = "WHL";
      break;
      case 10:
        label2 = "HYD";
      break;
      case 11:
        label2 = "FLCL";
      break;
      case 12:
        label2 = "C/B";
      break;
      default:
        label2 = "ERR";
      break;
    }
    disp.fillRoundRect(x,y,60,50,5,BUTTON_GREY);
    disp.setTextColor(TFT_WHITE); disp.setTextDatum(1);
    if(*_val == -1){
      disp.fillRect(x+7,y+8,44,2,TFT_BLACK);
      disp.fillRect(x+7,y+12,44,2,TFT_BLACK);
    } else {
      disp.fillRect(x+7,y+8,44,2,TFT_GREEN);
      disp.fillRect(x+7,y+12,44,2,TFT_GREEN);
    }
    disp.drawString(label2,x+30,y+25,2);
  }

//AIRBUS ROCKER SWITCH MED
  
  rSwM::rSwM(int _x, int _y, const char* _label, const char* _opt1, const char* _opt2, bool _bracket){
    x = _x;
    y = _y;
    label = _label;
    opt1 = _opt1;
    opt2 = _opt2;
    bracket = _bracket;
    options = 2;
  }

  rSwM::rSwM(int _x, int _y, const char* _label, const char* _opt1, const char* _opt2, const char* _opt3, bool _bracket){
    x = _x;
    y = _y;
    label = _label;
    opt1 = _opt1;
    opt2 = _opt2;
    opt3 = _opt3;
    bracket = _bracket;
    options = 3;
  }

  void rSwM::init(int *_val){
    val = _val;
    disp.setTextDatum(7);disp.setTextColor(TFT_WHITE);
    disp.drawRect(x,y,20,40,TFT_WHITE);
    disp.drawString(label,x+16,y+63,2); //label
    disp.setTextDatum(6);disp.setFreeFont(A1);
    disp.drawString(opt1,x+22,y+10); //option 1
    disp.drawString(opt2,x+22,y+40); //option 2
    disp.drawString(opt3,x+22,y+25); //option 2
    if(bracket == true){
      drawTouchBracket(x-10,y-10,60,80,15); //bracket if needed
    }
    draw();
  }

  void rSwM::run(){
    if(valOld != *val){
      draw();
      valOld = *val;
    }
  }

  void rSwM::draw(){
    disp.setTextDatum(3);disp.setTextColor(TFT_WHITE);
    if(options == 2){
      switch(*val){
        case 0:
          disp.fillRect(x+2,y+2,16,4,COLOUR_GREY);
          disp.fillRect(x+2,y+34,16,4,TFT_WHITE);
        break;
        case 1:
          disp.fillRect(x+2,y+2,16,4,TFT_GREEN);
          disp.fillRect(x+2,y+34,16,4,COLOUR_GREY);
        break;
        default:
          disp.fillRect(x+2,y+2,16,4,TFT_RED);
          disp.fillRect(x+2,y+34,16,4,TFT_RED);
        break;
      }
    }
    if(options == 3){
      switch(*val){
        case 0:
          disp.fillRect(x+2,y+2,16,4,TFT_GREEN);
          disp.fillRect(x+2,y+18,16,4,COLOUR_GREY);
          disp.fillRect(x+2,y+34,16,4,COLOUR_GREY);
        break;
        case 1:
          disp.fillRect(x+2,y+2,16,4,COLOUR_GREY);
          disp.fillRect(x+2,y+18,16,4,TFT_CYAN);
          disp.fillRect(x+2,y+34,16,4,COLOUR_GREY);
        break;
        case 2:
          disp.fillRect(x+2,y+2,16,4,COLOUR_GREY);
          disp.fillRect(x+2,y+18,16,4,COLOUR_GREY);
          disp.fillRect(x+2,y+34,16,4,TFT_WHITE);
        break;
        default:
          disp.fillRect(x+2,y+2,16,4,TFT_RED);
          disp.fillRect(x+2,y+18,16,4,TFT_RED);
          disp.fillRect(x+2,y+34,16,4,TFT_RED);
        break;
      }
    }
  }

  rSwDM::rSwDM(int _x, int _y, const char* _label, const char* _opt1, const char* _opt2, bool _bracket){
    x = _x;
    y = _y;
    label = _label;
    opt1 = _opt1;
    opt2 = _opt2;
    bracket = _bracket;
    options = 2;
  }

  rSwDM::rSwDM(int _x, int _y, const char* _label, const char* _opt1, const char* _opt2, const char* _opt3, bool _bracket){
    x = _x;
    y = _y;
    label = _label;
    opt1 = _opt1;
    opt2 = _opt2;
    opt3 = _opt3;
    bracket = _bracket;
    options = 3;
  }

  void rSwDM::init(int *_val1, int *_val2){
    val1 = _val1;
    val2 = _val2;
    disp.setTextDatum(7);disp.setTextColor(TFT_WHITE);
    disp.drawRect(x,y,15,40,TFT_WHITE);
    disp.drawRect(x+18,y,15,40,TFT_WHITE);
    disp.drawString(label,x+16,y+63,2); //label
    disp.setTextDatum(6);disp.setFreeFont(A1);
    disp.drawString(opt1,x+35,y+10);
    disp.drawString(opt2,x+35,y+25);
    disp.drawString(opt3,x+35,y+40);
    if(bracket == true){
      drawTouchBracket(x-10,y-10,70,80,15);
    }
    draw();
  }

  void rSwDM::run(){
    if(valOld != *val1){
      draw();
      valOld = *val1;
    }
    if(val2Old != *val2){
      draw();
      val2Old = *val2;
    }
  }

  void rSwDM::draw(){
    disp.setTextDatum(3);disp.setTextColor(TFT_WHITE);
      if(options == 2){
        switch(*val1){
          case 0:
            disp.fillRect(x+2,y+2,11,4,TFT_GREEN);
            disp.fillRect(x+2,y+34,11,4,COLOUR_GREY);
          break;
          case 1:
            disp.fillRect(x+2,y+2,11,4,COLOUR_GREY);
            disp.fillRect(x+2,y+34,11,4,COLOUR_GREY);
          break;
          case 2:
            disp.fillRect(x+2,y+2,11,4,COLOUR_GREY);
            disp.fillRect(x+2,y+34,11,4,TFT_WHITE);
          break;
          default:
            disp.fillRect(x+2,y+2,11,4,TFT_RED);
            disp.fillRect(x+2,y+34,11,4,TFT_RED);
          break;
        }
        switch(*val2){
          case 0:
            disp.fillRect(x+20,y+2,11,4,TFT_GREEN);
            disp.fillRect(x+20,y+34,11,4,COLOUR_GREY);
          break;
          case 1:
            disp.fillRect(x+20,y+2,11,4,COLOUR_GREY);
            disp.fillRect(x+20,y+34,11,4,COLOUR_GREY);
          break;
          case 2:
            disp.fillRect(x+20,y+2,11,4,COLOUR_GREY);
            disp.fillRect(x+20,y+34,11,4,TFT_WHITE);
          break;
          default:
            disp.fillRect(x+20,y+2,11,4,TFT_RED);
            disp.fillRect(x+20,y+34,11,4,TFT_RED);
          break;
        }
      }
      if(options == 3){
        switch(*val1){
          case 0:
            disp.fillRect(x+2,y+2,11,4,TFT_GREEN);
            disp.fillRect(x+2,y+18,11,4,COLOUR_GREY);
            disp.fillRect(x+2,y+34,11,4,COLOUR_GREY);
          break;
          case 1:
            disp.fillRect(x+2,y+2,11,4,COLOUR_GREY);
            disp.fillRect(x+2,y+18,11,4,TFT_CYAN);
            disp.fillRect(x+2,y+34,11,4,COLOUR_GREY);
          break;
          case 2:
            disp.fillRect(x+2,y+2,11,4,COLOUR_GREY);
            disp.fillRect(x+2,y+18,11,4,COLOUR_GREY);
            disp.fillRect(x+2,y+34,11,4,TFT_WHITE);
          break;
          default:
            disp.fillRect(x+2,y+2,11,4,TFT_RED);
            disp.fillRect(x+2,y+18,11,4,TFT_RED);
            disp.fillRect(x+2,y+34,11,4,TFT_RED);
          break;
        }
        switch(*val2){
          case 0:
            disp.fillRect(x+20,y+2,11,4,TFT_GREEN);
            disp.fillRect(x+20,y+18,11,4,COLOUR_GREY);
            disp.fillRect(x+20,y+34,11,4,COLOUR_GREY);
          break;
          case 1:
            disp.fillRect(x+20,y+2,11,4,COLOUR_GREY);
            disp.fillRect(x+20,y+18,11,4,TFT_CYAN);
            disp.fillRect(x+20,y+34,11,4,COLOUR_GREY);
          break;
          case 2:
            disp.fillRect(x+20,y+2,11,4,COLOUR_GREY);
            disp.fillRect(x+20,y+18,11,4,COLOUR_GREY);
            disp.fillRect(x+20,y+34,11,4,TFT_WHITE);
          break;
          default:
            disp.fillRect(x+20,y+2,11,4,TFT_RED);
            disp.fillRect(x+20,y+18,11,4,TFT_RED);
            disp.fillRect(x+20,y+34,11,4,TFT_RED);
          break;
        }
      }
  }

  //rocker switch medium wide version
  void rSwMWInit(int x, int y, const char **label, const char **label2, bool bracket){
    disp.setTextDatum(7);disp.setTextColor(TFT_WHITE);
    disp.drawRect(x,y,20,40,TFT_WHITE);
    disp.drawString(*label,x+10,y+60,2); //label
    disp.setTextDatum(6);disp.setFreeFont(A1);
    disp.drawString(label2[0],x+22,y+10); //option 1
    disp.drawString(label2[1],x+22,y+40); //option 2
    disp.drawString(label2[2],x+22,y+25); //option 2
    if(bracket == true){
      drawTouchBracket(x-10,y-10,60,80,15); //bracket if needed
    }
  }

  void rSwMWDraw(int x, int y, const char **label, int *value, int *values, int *colours){
    disp.setTextDatum(3);disp.setTextColor(TFT_WHITE);
    switch(*value){
      case 0:
        disp.fillRect(x+2,y+2,16,4,colours[3]);
        disp.fillRect(x+2,y+18,16,4,colours[3]);
        disp.fillRect(x+2,y+34,16,4,colours[0]);
        disp.drawString("0",50,10);
      break;
      case 1:
        disp.fillRect(x+2,y+2,16,4,colours[1]);
        disp.fillRect(x+2,y+18,16,4,colours[3]);
        disp.fillRect(x+2,y+34,16,4,colours[3]);
        disp.drawString("1",60,10);
      break;
      case 2:
        disp.fillRect(x+2,y+2,16,4,colours[3]);
        disp.fillRect(x+2,y+18,16,4,colours[2]);
        disp.fillRect(x+2,y+34,16,4,colours[3]);
        disp.drawString("2",70,10);
      break;
      default:
        disp.fillRect(x+2,y+2,16,4,TFT_RED);
        disp.fillRect(x+2,y+18,16,4,TFT_RED);
        disp.fillRect(x+2,y+34,16,4,TFT_RED);
        disp.drawString("ERR",70,10);
      break;
    }
  }
  
  rSwMW::rSwMW(int _x, int _y, int _options, int *_val, int *_val2, int *_values, const char *_label, const char **_label2, int *_colours, int *_colours2, bool _bracket){
    x = _x;
    y = _y;
    options = _options;
    val = _val;
    if(_val2 != NULL){
      val2Active = true;
      val2 = _val;
      colours2 = _colours2;
    }
    values = _values;
    label = _label;
    label2 = _label2;
    colours = _colours;
    bracket = _bracket;
  }

  rSwMW::rSwMW(int _x, int _y, int _options, int *_val, int *_values, const char *_label, const char **_label2, int *_colours, bool _bracket){
    x = _x;
    y = _y;
    options = _options;
    val = _val;
    values = _values;
    label = _label;
    label2 = _label2;
    colours = _colours;
    bracket = _bracket;
    val2 = NULL;
    colours2 = NULL;
  }
  
  rSwMW::rSwMW(){
  }

  void rSwMW::init(){
    disp.setTextDatum(7);disp.setTextColor(TFT_WHITE);
    disp.drawRect(x,y,20,40,TFT_WHITE);
    disp.drawString(label,x+10,y+60,2); //label
    disp.setTextDatum(6);disp.setFreeFont(A1);
    disp.drawString(label2[1],x+22,y+10); //option 1
    disp.drawString(label2[0],x+22,y+40); //option 2
    if(options == 3){
      disp.drawString(label2[2],x+22,y+25); //option 2
    }
    if(bracket == true){
      drawTouchBracket(x-10,y-10,60,80,15); //bracket if needed
    }
    if(val2 != NULL){
      val2Active = true;
    } else {
      val2Active = false;
    }
    draw();
  }

  void rSwMW::initSeparate(int _x, int _y, int _options, int *_val, int *_val2, int *_values, const char *_label, const char **_label2, int *_colours, int *_colours2, bool _bracket){
    x = _x;
    y = _y;
    options = _options;
    val = _val;
    values = _values;
    label = _label;
    label2 = _label2;
    colours = _colours;
    val2 = _val2;
    colours2 = _colours2;
    bracket = _bracket;
    disp.setTextDatum(7);disp.setTextColor(TFT_WHITE);
    disp.drawRect(x,y,20,40,TFT_WHITE);
    disp.drawString(label,x+10,y+60,2); //label
    disp.setTextDatum(6);disp.setFreeFont(A1);
    disp.drawString(label2[1],x+22,y+10); //option 1
    disp.drawString(label2[0],x+22,y+40); //option 2
    if(options == 3){
      disp.drawString(label2[2],x+22,y+25); //option 2
    }
    if(bracket == true){
      drawTouchBracket(x-10,y-10,60,80,15); //bracket if needed
    }
    if(val2 != NULL){
      val2Active = true;
    } else {
      val2Active = false;
    }
    draw();
  }

  void rSwMW::run(){
    if(valOld != *val){
      draw();
      valOld = *val;
    }
    if(val2Old != *val2){
      draw();
      val2Old = *val2;
    }
  }

  void rSwMW::draw(){disp.setTextDatum(3);disp.setTextColor(TFT_WHITE);
    int *drawColours;
    if(val2 != NULL){
      if(*val2 == 1){
        drawColours = colours2;
      } else {
        drawColours = colours;
      }
    } else {
        drawColours = colours;
    }
    if(*val == values[0]){
        disp.fillRect(x+2,y+2,16,4,drawColours[0]);
        if(options == 3){
          disp.fillRect(x+2,y+18,16,4,drawColours[0]);
        }
        disp.fillRect(x+2,y+34,16,4,drawColours[1]);
    }
    if(*val == values[1]){
        disp.fillRect(x+2,y+2,16,4,drawColours[2]);
        if(options == 3){
          disp.fillRect(x+2,y+18,16,4,drawColours[0]);
        }
        disp.fillRect(x+2,y+34,16,4,drawColours[0]);
    }
    if(*val == values[2]){
        disp.fillRect(x+2,y+2,16,4,drawColours[0]);
        if(options == 3){
          disp.fillRect(x+2,y+18,16,4,colours[3]);
        }
        disp.fillRect(x+2,y+34,16,4,drawColours[0]);
    }
  }

  rSwMN::rSwMN(int _x, int _y, int _options, int *_val, int *_val2, int *_values, const char *_label, const char **_label2, int *_colours, int *_colours2){
    x = _x;
    y = _y;
    options = _options;
    val = _val;
    if(_val2 != NULL){
      val2Active = true;
      val2 = _val;
      colours2 = _colours2;
    }
    values = _values;
    label = _label;
    label2 = _label2;
    colours = _colours;
  }

  rSwMN::rSwMN(int _x, int _y, int _options, int *_val, int *_values, const char *_label, const char **_label2, int *_colours){
    x = _x;
    y = _y;
    options = _options;
    val = _val;
    values = _values;
    label = _label;
    label2 = _label2;
    colours = _colours;
    val2 = NULL;
    colours2 = NULL;
  }

  rSwMN::rSwMN(){
  }
  
  void rSwMN::init(){
    disp.setTextDatum(7);disp.setTextColor(TFT_WHITE);
    disp.drawRect(x,y,12,40,TFT_WHITE);
    disp.drawString(label,x+6,y+63,2); //label
    disp.setTextDatum(6);disp.setFreeFont(A1);
    disp.drawString(label2[1],x+16,y+10); //option 1
    disp.drawString(label2[0],x+16,y+40); //option 2
    if(options == 3){
      disp.drawString(label2[2],x+16,y+25); //option 2
    }
    draw();
  }

  void rSwMN::initSeparate(int _x, int _y, int _options, int *_val, int *_val2, int *_values, const char *_label, const char **_label2, int *_colours, int *_colours2){
    x = _x;
    y = _y;
    options = _options;
    val = _val;
    values = _values;
    label = _label;
    label2 = _label2;
    colours = _colours;
    val2 = _val2;
    colours2 = _colours2;
    disp.setTextDatum(7);disp.setTextColor(TFT_WHITE);
    disp.drawRect(x,y,12,40,TFT_WHITE);
    disp.drawString(label,x+6,y+63,2); //label
    disp.setTextDatum(6);disp.setFreeFont(A1);
    disp.drawString(label2[1],x+16,y+10); //option 1
    disp.drawString(label2[0],x+16,y+40); //option 2
    if(options == 3){
      disp.drawString(label2[2],x+16,y+25); //option 2
    }
    draw();
  }

  void rSwMN::run(){
    if(valOld != *val){
      draw();
      valOld = *val;
    }
    if(val2Old != *val2){
      draw();
      val2Old = *val2;
    }
  }

  void rSwMN::draw(){disp.setTextDatum(3);disp.setTextColor(TFT_WHITE);
    int *drawColours;
    if(val2 != NULL){
      if(*val2 == 1){
        drawColours = colours2;
      } else {
        drawColours = colours;
      }
    } else {
        drawColours = colours;
    }
    if(*val == values[0]){
        disp.fillRect(x+1,y+1,10,4,drawColours[0]);
        if(options == 3){
          disp.fillRect(x+1,y+18,10,4,drawColours[0]);
        }
        disp.fillRect(x+1,y+35,10,4,drawColours[1]);
    }
    if(*val == values[1]){
        disp.fillRect(x+1,y+1,10,4,drawColours[2]);
        if(options == 3){
          disp.fillRect(x+1,y+18,10,4,drawColours[0]);
        }
        disp.fillRect(x+1,y+35,10,4,drawColours[0]);
    }
    if(*val == values[2]){
        disp.fillRect(x+1,y+1,10,4,drawColours[0]);
        if(options == 3){
          disp.fillRect(x+1,y+18,10,4,drawColours[3]);
        }
        disp.fillRect(x+1,y+35,10,4,drawColours[0]);
    }
  }
  
  void rSwMNInit(int x, int y, const char **label, const char **label2){
    disp.setTextDatum(7);disp.setTextColor(TFT_WHITE);
    disp.drawRect(x,y,12,40,TFT_WHITE);
    disp.drawString(*label,x+6,y+63,2); //label
    disp.setTextDatum(6);disp.setFreeFont(A1);
    disp.drawString(label2[0],x+16,y+10); //option 1
    disp.drawString(label2[1],x+16,y+40); //option 2
    disp.drawString(label2[2],x+16,y+25); //option 2
  }

  void rSwMNDraw(int x, int y, const char **label, int *value, int *values, int *colours){
    disp.setTextDatum(3);disp.setTextColor(TFT_WHITE);
    switch(*value){
      case 0:
        disp.fillRect(x+1,y+1,10,4,colours[3]);
        disp.fillRect(x+1,y+18,10,4,colours[3]);
        disp.fillRect(x+1,y+35,10,4,colours[0]);
      break;
      case 1:
        disp.fillRect(x+1,y+1,10,4,colours[1]);
        disp.fillRect(x+1,y+18,10,4,colours[3]);
        disp.fillRect(x+1,y+35,10,4,colours[3]);
      break;
      case 2:
        disp.fillRect(x+1,y+1,10,4,colours[3]);
        disp.fillRect(x+1,y+18,10,4,colours[2]);
        disp.fillRect(x+1,y+35,10,4,colours[3]);
      break;
      default:
        disp.fillRect(x+1,y+1,10,4,TFT_RED);
        disp.fillRect(x+1,y+18,10,4,TFT_RED);
        disp.fillRect(x+1,y+35,10,4,TFT_RED);
      break;
    }
  }

  abEngIgnit::abEngIgnit(int _x, int _y,int *_ignit, int *_eng[], int *_rng[]){
    x = _x;
    y = _y;
    ignit = _ignit;
    eng = _eng;
    rng = _rng;
  }

  void abEngIgnit::initD(){ 
    const char* labelsEmpty[3] = {"","",""};
    //engIgnitRot.init(ignit,swAngles,swLabel,false);
    engIgnitRot2.init(x+51,y+23,ignit,"",values012,swAngles,swLabel,false);
    dualEng1.initSeparate(x,y,2,eng[0],rng[0],engValues,engNum[0],nullLabels,colours,rngColour,false);
    dualEng2.initSeparate(x+80,y,2,eng[1],rng[1],engValues,engNum[1],nullLabels,colours,rngColour,false);
  }
  
  void abEngIgnit::runD(){
    //engIgnitRot.run();
    engIgnitRot2.run();
    dualEng1.run();
    dualEng1.run();
  }
  
  void abEngIgnit::drawD(int draw){
    int xVal[] = {0,80};
    if(*rng[draw] == 1){
      rSwMWDraw(x+xVal[draw],y,&engNum[draw],eng[draw],engValues,rngColour);
    } else {
      rSwMWDraw(x+xVal[draw],y,&engNum[draw],eng[draw],engValues,colours);
    }
  }

  void abEngIgnit::initQ(){
    const char* labelsEmpty[3] = {"","",""};
    //engIgnitRot.init(ignit,swAngles,swLabel,false);
    engIgnitRot2.init(x+51,y+23,ignit,"",values012,swAngles,swLabel,false);
    int xVal[] = {0,16,75,91};
    quadEng1.initSeparate(x+xVal[0],y,2,eng[0],rng[0],engValues,engNum[0],nullLabels,colours,rngColour);
    quadEng2.initSeparate(x+xVal[1],y,2,eng[1],rng[1],engValues,engNum[1],nullLabels,colours,rngColour);
    quadEng3.initSeparate(x+xVal[2],y,2,eng[2],rng[2],engValues,engNum[2],nullLabels,colours,rngColour);
    quadEng4.initSeparate(x+xVal[3],y,2,eng[3],rng[3],engValues,engNum[3],nullLabels,colours,rngColour);
  }

  void abEngIgnit::runQ(){
    //engIgnitRot.run();
    engIgnitRot2.run();
    /*for(int i = 0; i < 4; i++){
      if(engOld[i] != *eng[i] || rngOld[i] != *rng[i]){
        drawQ(i);
        engOld[i] = *eng[i];
        rngOld[i] = *rng[i];
      }
    }*/
    quadEng1.run();
    quadEng2.run();
    quadEng3.run();
    quadEng4.run();
  }

  void abEngIgnit::drawQ(int draw){
    int xVal[] = {0,16,75,91};
    if(*rng[draw] == 1){
      rSwMNDraw(x+xVal[draw],y,&engNum[draw],eng[draw],engValues,rngColour);
    } else {
      rSwMNDraw(x+xVal[draw],y,&engNum[draw],eng[draw],engValues,colours);
    }
  }

//ROUND BUTTON LARGE
  void rndBtnLAInit(int _x, int _y, bool _bracket, int _a, const char* _label1, const char* _label2){ //A TYPE CHANGES THE LABEL
    if(_bracket == true){
      drawTouchBracket(_x-35,_y-23,70,70,20);
    }
    rndBtnLADraw(_x,_y,_a,_label1,_label2);
    disp.fillCircle(_x,_y,10,COLOUR_GREY);
    //disp.fillRect(30,196,66,16,TFT_BLACK);
  }

  void rndBtnLA(int _x, int _y, int _a, int _aOld, const char* _label1, const char* _label2){
    if(_aOld != _a){
      rndBtnLADraw(_x,_y,_a,_label1,_label2);
      _aOld = _a;
    }
  }
  
  void rndBtnLADraw(int _x, int _y, int _a, const char* _label1, const char* _label2){
    switch(_a){
      case 0:
        disp.setTextDatum(7);disp.setFreeFont(FF17);
        disp.drawCircle(_x,_y,13,TFT_YELLOW);
        disp.setTextColor(TFT_BLACK);disp.drawString(_label2,_x,_y+38); 
        disp.setTextColor(TFT_ORANGE);disp.drawString(_label1,_x,_y+38); 
      break;
      case 1:
        disp.setTextDatum(7);disp.setFreeFont(FF17);
        disp.drawCircle(_x,_y,13,TFT_CYAN);
        disp.setTextColor(TFT_BLACK);disp.drawString(_label1,_x,_y+38); 
        disp.setTextColor(TFT_ORANGE);disp.drawString(_label2,_x,_y+38);
      break;
      default:
        disp.setTextDatum(7);disp.setFreeFont(FF17);
        disp.drawCircle(_x,_y,13,TFT_RED);
        disp.setTextColor(TFT_BLACK);disp.drawString(_label1,_x,_y+38); 
        disp.setTextColor(TFT_RED);disp.drawString("ERR",_x,_y+38);
      break;
    }
  }

  void rndBtnLTInit(int _x, int _y, const char* _label, int _a, bool _bracket){ //A TYPE CHANGES THE LABEL
    if(_bracket == true){
      drawTouchBracket(_x-35,_y-23,70,70,20);
    }
    disp.setTextDatum(7);disp.setFreeFont(FF17);
    disp.setTextColor(TFT_ORANGE);disp.drawString(_label,_x,_y+38); 
    rndBtnLTDraw(_x, _y, _a);
  }

  void rndBtnLT(int _x, int _y, int _a, int _aOld){
    if(_aOld != _a){
      rndBtnLTDraw(_x, _y, _a);
      _aOld = _a;
    }
  }

  void rndBtnLTDraw(int _x, int _y, int _a){
    switch(_a){
      case 0:
        disp.drawCircle(_x,_y,12,TFT_BLACK);
      break;
      case 1:
        disp.drawCircle(_x,_y,12,TFT_GREEN);
      break;
      default:
        disp.drawCircle(_x,_y,12,TFT_RED);
      break;
    }
  }

  /*class rndBtnLM{ //round button mode-change, large
      public:
        rndBtnLM();
        void init();
        void run();
        void draw();
      private:
        int x,y,*val,
    };*/
    
  rndBtnL::rndBtnL(int x,int y,int *val,const char* label,bool bracket){ //changes mode eg. spd/mach
    this->x = x;
    this->y = y;
    this->val = val;
    this->label = label;
    this->bracket = bracket;
  }

  void rndBtnL::init(){
    if(bracket == true){
      drawTouchBracket(x-35,y-23,70,70,20);
    }
    disp.setTextDatum(7);disp.setFreeFont(FF17);
    disp.setTextColor(obAccentColour);disp.drawString(label,x,y+38); 
    draw();
    disp.fillCircle(x,y,10,obButtonColour);
  }

  void rndBtnL::run(){
    if(valOld != *val){
      draw();
      valOld = *val;
    }
  }
  
  void rndBtnL::draw(){
    switch(*val){
      case 0:
        disp.drawCircle(x,y,10,obButtonColour);
      break;
      case 1:
        disp.drawCircle(x,y,13,TFT_GREEN);
      break;
      default:
        disp.drawCircle(x,y,13,TFT_RED);
      break;
    }
  }

  rndBtnLM::rndBtnLM(int x,int y,int *val,const char** label,int *colours,bool bracket){ //changes mode eg. spd/mach
    this->x = x;
    this->y = y;
    this->val = val;
    this->label = label;
    this->colours = colours;
    this->bracket = bracket;
  }

  void rndBtnLM::init(){
    if(bracket == true){
      drawTouchBracket(x-35,y-23,70,70,20);
    }
    draw();
    disp.fillCircle(x,y,10,obButtonColour);
  }

  void rndBtnLM::run(){
    if(valOld != *val){
      draw();
      valOld = *val;
    }
  }
  
  void rndBtnLM::draw(){
    switch(*val){
      case 0:
        disp.setTextDatum(7);disp.setFreeFont(FF17);
        disp.drawCircle(x,y,10,colours[0]);
        disp.setTextColor(TFT_BLACK);disp.drawString(label[1],x,y+38); 
        disp.setTextColor(obAccentColour);disp.drawString(label[0],x,y+38); 
      break;
      case 1:
        disp.setTextDatum(7);disp.setFreeFont(FF17);
        disp.drawCircle(x,y,13,colours[1]);
        disp.setTextColor(TFT_BLACK);disp.drawString(label[0],x,y+38); 
        disp.setTextColor(obAccentColour);disp.drawString(label[1],x,y+38);
      break;
      default:
        disp.setTextDatum(7);disp.setFreeFont(FF17);
        disp.drawCircle(x,y,13,TFT_RED);
        disp.setTextColor(TFT_BLACK);disp.drawString("ERR",x,y+38); 
        disp.setTextColor(TFT_RED);disp.drawString("ERR",x,y+38);
      break;
    }
  }

  rndBtnM::rndBtnM(int x,int y,int *val,const char* label){ //changes mode eg. spd/mach
    this->x = x;
    this->y = y;
    this->val = val;
    this->label = label;
  }

  void rndBtnM::init(){
    disp.setTextDatum(7);
    disp.setTextColor(obAccentColour);disp.drawString(label,x,y+33,2); 
    draw();
    disp.fillCircle(x,y,7,obButtonColour);
  }

  void rndBtnM::run(){
    if(valOld != *val){
      draw();
      valOld = *val;
    }
  }
  
  void rndBtnM::draw(){
    switch(*val){
      case 0:
        disp.drawCircle(x,y,9,obButtonColour);
      break;
      case 1:
        disp.drawCircle(x,y,9,TFT_GREEN);
      break;
      default:
        disp.drawCircle(x,y,9,TFT_RED);
      break;
    }
  }

  rndBtnMM::rndBtnMM(int x,int y,int *val,const char** label,int *colours){ //changes mode eg. spd/mach
    this->x = x;
    this->y = y;
    this->val = val;
    this->label = label;
    this->colours = colours;
  }

  void rndBtnMM::init(){
    draw();
    disp.fillCircle(x,y,7,obButtonColour);
  }

  void rndBtnMM::run(){
    if(valOld != *val){
      draw();
      valOld = *val;
    }
  }
  
  void rndBtnMM::draw(){
    switch(*val){
      case 0:
        disp.setTextDatum(7);
        disp.drawCircle(x,y,9,colours[0]);
        disp.setTextColor(TFT_BLACK);disp.drawString(label[1],x,y+33,2); 
        disp.setTextColor(obAccentColour);disp.drawString(label[0],x,y+33,2); 
      break;
      case 1:
        disp.setTextDatum(7);
        disp.drawCircle(x,y,9,colours[1]);
        disp.setTextColor(TFT_BLACK);disp.drawString(label[0],x,y+33,2); 
        disp.setTextColor(obAccentColour);disp.drawString(label[1],x,y+33,2);
      break;
      default:
        disp.setTextDatum(7);
        disp.drawCircle(x,y,9,TFT_RED);
        disp.setTextColor(TFT_BLACK);disp.drawString("ERR",x,y+33,2); 
        disp.setTextColor(TFT_RED);disp.drawString("ERR",x,y+33,2);
      break;
    }
  }

//ROUND MOM BUTTON

  void rndMBtnL(int _x, int _y, const char* label){
    drawTouchBracket(_x-18,_y-23,35,50,10);
    disp.drawString(label,_x,_y+43,2);
    disp.fillCircle(_x,_y,10,COLOUR_GREY);
  }

  void rndMBtnL(int _x, int _y, bool _pressed){
    if(_buttonTimerPull == 1){
      _buttonTimer = _currentMillis;
    }
    disp.drawCircle(_x,_y,12,TFT_YELLOW);
    if(_currentMillis - _buttonTimer > 200){
      disp.drawCircle(_x,_y,12,TFT_BLACK);
    }
  }

  rndMBtnS::rndMBtnS(int _x, int _y, const char* _label){
    x = _x;
    y = _y;
    label = _label;
  }

  void rndMBtnS::init(bool _pressed){
    pressed = _pressed;
    pressedOld = _pressed;
    disp.setTextDatum(7);
    disp.drawString(label,x,y+32,2);
    disp.fillCircle(x,y,10,COLOUR_GREY);
  }

  void rndMBtnS::run(bool _pressed){
    if(pressedOld != pressed){
      if(_pressed == 1){
        disp.drawCircle(x,y,12,TFT_YELLOW);
      } else {
        disp.drawCircle(x,y,12,TFT_BLACK);
      }
      pressedOld = pressed;
    }
  }

//AIRBUS CABIN CALL BTN MED

  void callBtnM(int _x, int _y){
    disp.setTextDatum(7);
    drawTouchBracket(_x-18,_y-23,35,55,10);
    disp.drawString("CALL",_x,_y+52,2);
    disp.fillCircle(_x,_y,10,COLOUR_GREY);
  }
  
  void callBtnM(int _x, int _y, bool _pressed, int timer){
    if(_pressed == 1){
      disp.drawCircle(_x,_y,12,TFT_YELLOW);
    } else {
      disp.drawCircle(_x,_y,12,TFT_BLACK);
    }
    disp.setTextDatum(7);
      if(_currentMillis - timer <= 2100){
        if(_currentMillis - timer >= 0 && _currentMillis - timer <= 200){ 
        }
        if(_currentMillis - timer >= 200 && _currentMillis - timer <= 250){ 
        }
        if(_currentMillis - timer >= 1200 && _currentMillis - timer <= 1250){
          disp.fillCircle(_x,_y,10,TFT_GREEN);
          disp.setTextColor(TFT_MAGENTA);disp.drawString("ding",_x,_y+28,2);
        }
        if(_currentMillis - timer >= 2000){
          disp.fillCircle(_x,_y,10,TFT_MAGENTA);
          disp.setTextColor(TFT_BLACK);disp.drawString("ding",_x,_y+28,2);
          disp.setTextColor(TFT_YELLOW);disp.drawString("dong",_x,_y+28,2);
        }
      }
      if(_currentMillis - timer >= 3300){
        disp.fillCircle(_x,_y,10,COLOUR_GREY);
        disp.setTextColor(TFT_BLACK);disp.drawString("dong",_x,_y+28,2);
      }
  }

//FCU DISPLAYS
  //FCU Heading Window
    void abFcuHdgInit(int _x, int _y, int *_val, int *_label, int *_mgd){
      static int valOld;
      abFcuHdgLabel(_x, _y, *_label);
      abFcuHdgVal(_x, _y, *_val,valOld);
      abFcuHdgMgd(_x,_y, *_mgd);
    }

    void abFcuHdg(int _x, int _y, int *_val, int *_label, int *_mgd){ //REFRESH HEADER
      static int _valOld;
      static int _labelOld;
      static int _mgdOld;
      if(_valOld != *_val){
        abFcuHdgVal(_x, _y,*_val,_valOld);
        _valOld = *_val;
      }
      if(_mgdOld != *_mgd){
        abFcuHdgMgd(_x,_y,*_mgd);
        _mgdOld = *_mgd;
      }
      if(_labelOld != *_label){
        abFcuHdgLabel(_x,_y,*_label);
        abFcuHdgVal(_x,_y,*_val,_valOld);
        _labelOld = *_label;
      }
    }

    void abFcuHdgVal(int _x, int _y, int _val, int _valOld){
      disp.setTextDatum(0);
      String fcuHdgDisp;
        if(_val < 0){
          fcuHdgDisp = "---";
        } else {
          if(_val < 10){
            fcuHdgDisp = "00" + String(_val);
          } else {
            if(_val < 100){
              fcuHdgDisp = "0" + String(_val);
            } else {
              fcuHdgDisp = String(_val);
            }
          }
        }
      String fcuHdgDispOld;
      
        if(_valOld == -1){
          fcuHdgDispOld = "---";
        } else {
          if(_valOld < 10){
            fcuHdgDispOld = "00" + String(_valOld);
          } else {
            if(_valOld < 100){
              fcuHdgDispOld = "0" + String(_valOld);
            } else {
              fcuHdgDispOld = String(_valOld);
            }
          }
        }
      disp.setFreeFont(SS2);
      disp.setTextColor(TFT_BLACK);disp.drawString(fcuHdgDispOld,_x+23,_y+44);
      disp.setTextColor(TFT_ORANGE);disp.drawString(fcuHdgDisp,_x+23,_y+44);
    }

    void abFcuHdgMgd(int _x, int _y, int _mgd){
      disp.setFreeFont(FF17);disp.setTextDatum(0);
      if(_mgd == 1){
        disp.fillCircle(_x+125,_y+64,6,TFT_ORANGE);
        //disp.drawLine(278,60,278,70,TFT_ORANGE);
        disp.setTextColor(TFT_ORANGE);disp.drawString("LAT",_x+110,_y+25);
        } else {
          disp.fillCircle(_x+125,_y+64,6,TFT_BLACK);
          //disp.drawLine(278,60,278,70,TFT_BLACK);
          disp.setTextColor(TFT_BLACK);disp.drawString("LAT",_x+110,_y+25);
        } 
    }

    void abFcuHdgLabel(int _x, int _y, int _label){
      disp.setFreeFont(FF17);disp.setTextDatum(0);
      switch(_label){
        case 0:
          disp.setTextColor(COLOUR_GREY);disp.drawString("TRK",_x+63,_y+25);
          disp.setTextColor(TFT_ORANGE);disp.drawString("HDG",_x+20,_y+25);
        break;
        case 1:
          disp.setTextColor(TFT_ORANGE);disp.drawString("TRK",_x+63,_y+25);
          disp.setTextColor(COLOUR_GREY);disp.drawString("HDG",_x+20,_y+25);
        break;
        default:
          disp.setTextColor(TFT_RED);disp.drawString("ERR",_x+63,_y+25);
          disp.setTextColor(TFT_RED);disp.drawString("ERR",_x+20,_y+25);
        break;
      }
    }

    abFcuSpdA380::abFcuSpdA380(int _x, int _y){
      x = _x;
      y = _y;
    }

    void abFcuSpdA380::init(float *_spd, int *_spdMach){
      spd = _spd;
      spdMach = _spdMach;
      drawLabel();
      drawSpdVal();
    }

    void abFcuSpdA380::run(){
      if(spdOld != *spd){
        drawSpdVal();
        spdOld = *spd;
      }
      if(spdMachOld != *spdMach){
        drawLabel();
        spdMachOld = *spdMach;
      }
    }

    void abFcuSpdA380::drawLabel(){
      disp.setTextDatum(0);disp.setTextColor(COLOUR_GREY); disp.setFreeFont(FF17);disp.setTextSize(1);
        switch(*spdMach){
          case 0:
            disp.drawString("MACH",x+60,y+24);
            disp.setTextColor(TFT_ORANGE);disp.drawString("SPD",x+19,y+24);
          break;
          case 1:
            disp.drawString("SPD",x+19,y+24);
            disp.setTextColor(TFT_ORANGE);disp.drawString("MACH",x+60,y+24);
          break;
          default:
            disp.drawString("ERR",x+19,y+24);
            disp.setTextColor(TFT_RED);disp.drawString("ERR",x+60,y+24);
          break;
        }
    }

    void abFcuSpdA380::drawSpdVal(){
      disp.setFreeFont(SS2);disp.setTextDatum(0);
      disp.setTextColor(TFT_BLACK);
      if(spdOld == -1){
        if(spdMachOld == 0){
          disp.drawString("---",x+23,y+44);
        } else {
          disp.drawString("-.--",x+23,y+44);
          }
        } else {
          if(spdOld < 1){
            disp.drawFloat(spdOld,2,x+23,y+44);
          }
          if(spdOld > 1){
            disp.drawFloat(spdOld,0,x+23,y+44);
          }
        }
      disp.setTextColor(TFT_ORANGE);
      if(*spd == -1){
        if(*spdMach == 0){
          disp.drawString("---",x+23,y+44);
        } else {
          disp.drawString("-.--",x+23,y+44);
          }
        } else {
          if(*spd < 1){
            disp.drawFloat(*spd,2,x+23,y+44);
          }
          if(*spd > 1){
            disp.drawFloat(*spd,0,x+23,y+44);
          }
        }
    }
    
    void abFcuSpdA380::testSpd(int interval, bool mach){
      static int tick;
      int currentMillis = millis();
      /*static int spdSet = 1;
      if(spdSet == 1){
        if(mach){
          *spd = 0.2;
        } else {
        *spd = 100;
        }
        spdSet = 0;
      }*/
      if(currentMillis - tick > interval){
        if(mach){
          *spd += 0.02;
          if(*spd > 0.9){
            *spd = 0.2;
          }
        } else {
          *spd++;
          if(*spd > 350){
            *spd = 100;
          }
        }
        tick = currentMillis;
        Serial.println(*spd);
      }
    }

    abFcuHdgA380::abFcuHdgA380(int _x, int _y){
      x = _x;
      y = _y;
    }

    void abFcuHdgA380::init(int *_hdg,int *_vsFpa){
      hdg = _hdg;
      vsFpa = _vsFpa;
      drawLabel();
      drawHdgVal();
    }

    void abFcuHdgA380::run(){
      if(vsFpaOld != *vsFpa){
        drawLabel();
        vsFpaOld = *vsFpa;
      }
      if(hdgOld != *hdg){
        drawHdgVal();
        hdgOld = *hdg;
      }
    }

    void abFcuHdgA380::drawLabel(){
      disp.setFreeFont(FF17);disp.setTextDatum(0);
      switch(*vsFpa){
        case 0:
          disp.setTextColor(COLOUR_GREY);disp.drawString("TRK",x+63,y+25);
          disp.setTextColor(TFT_ORANGE);disp.drawString("HDG",x+20,y+25);
        break;
        case 1:
          disp.setTextColor(TFT_ORANGE);disp.drawString("TRK",x+63,y+25);
          disp.setTextColor(COLOUR_GREY);disp.drawString("HDG",x+20,y+25);
        break;
        default:
          disp.setTextColor(TFT_RED);disp.drawString("ERR",x+63,y+25);
          disp.setTextColor(TFT_RED);disp.drawString("ERR",x+20,y+25);
        break;
      }
    }

    void abFcuHdgA380::drawHdgVal(){
      disp.setTextDatum(0);
      String fcuHdgDisp;
        if(*hdg < 0){
          fcuHdgDisp = "---";
        } else {
          if(*hdg < 10){
            fcuHdgDisp = "00" + String(*hdg);
          } else {
            if(*hdg < 100){
              fcuHdgDisp = "0" + String(*hdg);
            } else {
              fcuHdgDisp = String(*hdg);
            }
          }
        }
      String fcuHdgDispOld;
        if(hdgOld == -1){
          fcuHdgDispOld = "---";
        } else {
          if(hdgOld < 10){
            fcuHdgDispOld = "00" + String(hdgOld);
          } else {
            if(hdgOld < 100){
              fcuHdgDispOld = "0" + String(hdgOld);
            } else {
              fcuHdgDispOld = String(hdgOld);
            }
          }
        }
      disp.setFreeFont(SS2);
      disp.setTextColor(TFT_BLACK);disp.drawString(fcuHdgDispOld,x+23,y+44);
      disp.setTextColor(TFT_ORANGE);disp.drawString(fcuHdgDisp,x+23,y+44);
    }
    
    abFcuAltA380::abFcuAltA380(int _x, int _y){
      x = _x;
      y = _y;
    }

    void abFcuAltA380::init(int *_alt, int *_inc){
      alt = _alt;
      inc = _inc;
      disp.setTextColor(TFT_ORANGE); disp.setFreeFont(FF17);disp.setTextDatum(6);
      disp.drawString("ALT",x+19,y+44);
      drawAltVal();
      drawInc();
    }

    void abFcuAltA380::run(){
      if(altOld != *alt){
        drawAltVal();
        altOld = *alt;
      }
      if(incOld != *inc){
        drawInc();
        incOld = *inc;
      }
    }

    void abFcuAltA380::drawAltVal(){
      String fcuAltDisp;
      String fcuAltDispOld;
      if(*alt > 9999){
        fcuAltDisp = String(*alt);
      } else {
        if(*alt > 999){
          fcuAltDisp = "0" + String(*alt);
        } else {
          fcuAltDisp = "00" + String(*alt);
        }
      }
      if(altOld > 9999){
        fcuAltDispOld = String(altOld);
      } else {
        if(altOld > 999){
          fcuAltDispOld = "0" + String(altOld);
        } else {
          fcuAltDispOld = "00" + String(altOld);
        }
      }
      disp.setFreeFont(SS2);disp.setTextDatum(0);
      disp.setTextColor(TFT_BLACK);disp.drawString(fcuAltDispOld,x+20,y+45);
      disp.setTextColor(TFT_ORANGE);disp.drawString(fcuAltDisp,x+20,y+45);
    }

    void abFcuAltA380::drawInc(){
      disp.setTextDatum(0);
      switch(*inc){
        case 100:
          disp.drawRect(x+19,y+86,29,18,TFT_WHITE);//100
          disp.drawRect(x+54,y+86,39,18,COLOUR_GREY);//1000
          disp.setTextColor(TFT_WHITE);disp.drawString("100",x+21,y+87,2);
          disp.setTextColor(COLOUR_GREY);disp.drawString("1000",x+57,y+87,2);
        break;
        case 1000:
          disp.drawRect(x+19,y+86,29,18,COLOUR_GREY);//100
          disp.drawRect(x+54,y+86,39,18,TFT_WHITE);//1000
          disp.setTextColor(COLOUR_GREY);disp.drawString("100",x+21,y+87,2);
          disp.setTextColor(TFT_WHITE);disp.drawString("1000",x+57,y+87,2);
        break;
        default:
          disp.drawRect(x+19,y+86,29,18,TFT_RED);//100
          disp.drawRect(x+54,y+86,39,18,TFT_RED);//1000
          disp.setTextColor(TFT_RED);disp.drawString("ERR",x+21,y+87,2);
          disp.setTextColor(TFT_RED);disp.drawString("ERR",x+57,y+87,2);
        break;
      }
    }
    
    abFcuVsA380::abFcuVsA380(int _x, int _y){
      x = _x;
      y = _y;
    }

    void abFcuVsA380::init(int *_vs, int *_mgd, int *_fpaOn, float *_fpa){
      vs = _vs;
      mgd = _mgd;
      fpaOn = _fpaOn;
      fpa = _fpa;
      drawLabel();
      drawVs();
    }

    void abFcuVsA380::run(){
      if(fpaOld != *fpa){
        drawLabel();
        drawVs();
        fpaOld = *fpa;
      }
      if(vsOld != *vs){
        drawVs();
        vsOld = *vs;
      }
      if(mgdOld != *mgd){
        drawVs();
        mgdOld = *mgd;
      }
      if(fpaOnOld != *fpaOn){
        drawVs();
        fpaOnOld = *fpaOn;
      }
    }

    void abFcuVsA380::drawLabel(){
      disp.setTextDatum(0);disp.setTextColor(COLOUR_GREY);disp.setFreeFont(FF17);
      switch(*fpaOn){
        case 0:
          disp.drawString("FPA",x+54,y+24);
          disp.setTextColor(TFT_ORANGE);disp.drawString("V/S",x+19,y+24);
        break;
        case 1:
          disp.drawString("V/S",x+19,y+24);
          disp.setTextColor(TFT_ORANGE);disp.drawString("FPA",x+54,y+24);
        break;
        default:
          disp.drawString("ERR",x+19,y+24);
          disp.setTextColor(TFT_RED);disp.drawString("ERR",x+54,y+24);
        break;
      }
    }

    void abFcuVsA380::drawVs(){
      disp.setTextDatum(0);disp.setFreeFont(SS2);
      String fcuVsDisp;
      String fcuVsDispOld;
      disp.setTextColor(TFT_BLACK);
      if(!fpaOnOld){
        if(mgdOld == 1){
          fcuVsDispOld = "-----";
        } else {
          if(vsOld == 0){
            fcuVsDispOld = "+00oo"; //fcu display 00 then 00oo
          } else {
          if(vsOld < 0){ //VS negative value
            if(vsOld < -9){
              fcuVsDispOld = "-" + String(vsOld-vsOld*2) + "oo";
            } else {
              fcuVsDispOld = "-0" + String(vsOld-vsOld*2) + "oo";
            }
          } else { //VS positive value
            if(vsOld > 10){
              fcuVsDispOld = "+" + String(vsOld) + "oo";
            } else {
              fcuVsDispOld = "+0" + String(vsOld) + "oo";
            }
            }
          }
        }
        disp.drawString(fcuVsDispOld,x+19,y+45);
      } else {
        if(mgdOld == 1){
          disp.drawString("----",x+19,y+45);
          } else {
          if(fpaOld < 0){
            disp.drawString("-",x+19,y+45);
          } else {
            disp.drawString("+",x+19,y+45);
          }
          disp.drawFloat(fpaOld,1,x+45,y+45);
        }
      }
      disp.setTextColor(TFT_ORANGE);
      if(!*fpaOn){
        if(*mgd == 1){
          fcuVsDisp = "----"; //managed dashes
          } else {
          if(*vs == 0){
            fcuVsDisp = "+00oo"; //fcu display 00 then 00oo
          } else {
          if(*vs < 0){ //VS negative value
            if(*vs < -10){
              fcuVsDisp = "-" + String(*vs-*vs*2) + "oo";
            } else {
              fcuVsDisp = "-0" + String(*vs-*vs*2) + "oo";
            }
          } else { //VS positive value
            if(*vs > 9){
              fcuVsDisp = "+" + String(*vs) + "oo";
            } else {
              fcuVsDisp = "+0" + String(*vs) + "oo";
            }
            }
          }
        }
        disp.drawString(fcuVsDisp,x+19,y+45);
      } else {
        if(*mgd == 1){
          disp.drawString("----",x+19,y+45);
          } else {
          if(*fpa < 0){
            disp.drawString("-",x+19,y+45);
          } else {
            disp.drawString("+",x+19,y+45);
          }
          disp.drawFloat(*fpa,1,x+45,y+45);
        }
      }
    }

    bgMcpSpd::bgMcpSpd(int _x, int _y, float *_spdMach, int *_unit, int *_mgd){
      x = _x;
      y = _y;
      spdMach = _spdMach;
      unit = _unit;
      mgd = _mgd;
    }

    void bgMcpSpd::init(){
      if(spdMach != NULL && unit != NULL && mgd != NULL){
        drawVal();
        drawLabel();
      }
    }

    void bgMcpSpd::run(){
      if(mgdOld != *mgd || unitOld != *unit){
        drawLabel();
        if(mgdOld != *mgd){
          drawVal();
          Serial.println("mgd");
        }
        if(unitOld != *unit){
          drawVal();
          Serial.println("unit");
        }
        mgdOld = *mgd;
        unitOld = *unit;
      }
      if(spdMachOld != *spdMach){
        drawVal();
        Serial.println("spdmach");
        spdMachOld = *spdMach;
      }
    }

    void bgMcpSpd::drawVal(){
      disp.setFreeFont(SS2);disp.setTextDatum(0);
      disp.setTextColor(TFT_BLACK);
      if(unitOld == 0){
        disp.drawNumber(spdMachOld,x+23,y+44);
      } else {
        disp.drawFloat(spdMachOld,2,x+23,y+44);
      }
      disp.setTextColor(boeingLtColour);
      if(*unit == 0){
        disp.drawNumber(*spdMach,x+23,y+44);
      } else {
        disp.drawFloat(*spdMach,2,x+23,y+44);
      } 
      /*if(*mgd == 0){
        if(*unit == 0){
          disp.drawString("---",x+23,y+44);
        } else {
          disp.drawString("-.--",x+23,y+44);
        }
      } else {
        if(*unit == 0){
            disp.drawNumber(*spdMach,x+23,y+44);
          } else {
            disp.drawFloat(*spdMach,2,x+23,y+44);
          }
      }*/
    }

    void bgMcpSpd::drawLabel(){
      disp.setTextDatum(0);disp.setTextColor(TFT_BLACK); disp.setFreeFont(FF17);disp.setTextSize(1);
        switch(*unit){
          case 0:
            disp.drawString("MACH",x+19,y+24);
            disp.setTextColor(boeingLtColour);disp.drawString("IAS",x+19,y+24);
          break;
          case 1:
            disp.drawString("IAS",x+19,y+24);
            disp.setTextColor(boeingLtColour);disp.drawString("MACH",x+19,y+24);
          break;
          default:
            disp.drawString("ERR",x+19,y+24);
            disp.setTextColor(TFT_RED);disp.drawString("ERR",x+19,y+24);
          break;
        }
    }

    bgMcpHdg::bgMcpHdg(int _x, int _y, int *_hdg, int *_trk){
      x = _x;
      y = _y;
      hdg = _hdg;
      trk = _trk;
    }

    void bgMcpHdg::init(){
      drawLabel();
      drawVal();
    }

    void bgMcpHdg::run(){
      if(trkOld != *trk){
        drawLabel();
        trkOld = *trk;
      }
      if(hdgOld != *hdg){
        drawVal();
        hdgOld = *hdg;
      }
    }

    void bgMcpHdg::drawLabel(){
      disp.setFreeFont(FF17);disp.setTextDatum(0);
      switch(*trk){
        case 0:
          disp.setTextColor(TFT_BLACK);disp.drawString("TRK",x+20,y+25);
          disp.setTextColor(boeingAcntColour);disp.drawString("HDG",x+20,y+25);
        break;
        case 1:
          disp.setTextColor(boeingAcntColour);disp.drawString("TRK",x+20,y+25);
          disp.setTextColor(TFT_BLACK);disp.drawString("HDG",x+20,y+25);
        break;
        default:
          disp.setTextColor(TFT_RED);disp.drawString("ERR",x+63,y+25);
          disp.setTextColor(TFT_RED);disp.drawString("ERR",x+20,y+25);
        break;
      }
    }

    void bgMcpHdg::drawVal(){
      disp.setTextDatum(0);
      String fcuHdgDisp;
      if(*hdg < 10){
        fcuHdgDisp = "00" + String(*hdg);
      } else {
        if(*hdg < 100){
          fcuHdgDisp = "0" + String(*hdg);
        } else {
          fcuHdgDisp = String(*hdg);
        }
      }
      String fcuHdgDispOld;
      if(hdgOld < 10){
        fcuHdgDispOld = "00" + String(hdgOld);
      } else {
        if(hdgOld < 100){
          fcuHdgDispOld = "0" + String(hdgOld);
        } else {
          fcuHdgDispOld = String(hdgOld);
        }
      }
      disp.setFreeFont(SS2);
      disp.setTextColor(TFT_BLACK);disp.drawString(fcuHdgDispOld,x+23,y+44);
      disp.setTextColor(boeingAcntColour);disp.drawString(fcuHdgDisp,x+23,y+44);
    }
    
    bgMcpAlt::bgMcpAlt(int _x, int _y, int *_alt, int *_inc){
      x = _x;
      y = _y;
      alt = _alt;
      inc = _inc;
    }

    void bgMcpAlt::init(){
      disp.setTextColor(boeingAcntColour); disp.setFreeFont(FF17);disp.setTextDatum(6);
      disp.drawString("ALT",x+19,y+44);
      drawAltVal();
      drawInc();
    }

    void bgMcpAlt::run(){
      if(altOld != *alt){
        drawAltVal();
        altOld = *alt;
      }
      if(incOld != *inc){
        drawInc();
        incOld = *inc;
      }
    }

    void bgMcpAlt::drawAltVal(){
      String fcuAltDisp;
      String fcuAltDispOld;
      if(*alt > 9999){
        fcuAltDisp = String(*alt);
      } else {
        if(*alt > 999){
          fcuAltDisp = "0" + String(*alt);
        } else {
          fcuAltDisp = "00" + String(*alt);
        }
      }
      if(altOld > 9999){
        fcuAltDispOld = String(altOld);
      } else {
        if(altOld > 999){
          fcuAltDispOld = "0" + String(altOld);
        } else {
          fcuAltDispOld = "00" + String(altOld);
        }
      }
      disp.setFreeFont(SS2);disp.setTextDatum(0);
      disp.setTextColor(TFT_BLACK);disp.drawString(fcuAltDispOld,x+20,y+45);
      disp.setTextColor(boeingAcntColour);disp.drawString(fcuAltDisp,x+20,y+45);
    }

    void bgMcpAlt::drawInc(){
      disp.setTextDatum(0);
      switch(*inc){
        case 100:
          disp.drawRect(x+19,y+86,29,18,boeingAcntColour);//100
          disp.drawRect(x+54,y+86,39,18,COLOUR_GREY);//1000
          disp.setTextColor(boeingAcntColour);disp.drawString("100",x+21,y+87,2);
          disp.setTextColor(COLOUR_GREY);disp.drawString("1000",x+57,y+87,2);
        break;
        case 1000:
          disp.drawRect(x+19,y+86,29,18,COLOUR_GREY);//100
          disp.drawRect(x+54,y+86,39,18,boeingAcntColour);//1000
          disp.setTextColor(COLOUR_GREY);disp.drawString("100",x+21,y+87,2);
          disp.setTextColor(boeingAcntColour);disp.drawString("1000",x+57,y+87,2);
        break;
        default:
          disp.drawRect(x+19,y+86,29,18,TFT_RED);//100
          disp.drawRect(x+54,y+86,39,18,TFT_RED);//1000
          disp.setTextColor(TFT_RED);disp.drawString("ERR",x+21,y+87,2);
          disp.setTextColor(TFT_RED);disp.drawString("ERR",x+57,y+87,2);
        break;
      }
    }
    
    bgMcpVs::bgMcpVs(int _x, int _y,int *_vs, int *_mgd, int *_fpaOn, float *_fpa){
      x = _x;
      y = _y;
      vs = _vs;
      mgd = _mgd;
      fpaOn = _fpaOn;
      fpa = _fpa;
    }

    void bgMcpVs::init(){
      fpaOld = *fpa;
      vsOld = *vs;
      mgdOld = *mgd;
      fpaOnOld = *fpaOn;
      drawLabel();
      drawVs();
    }

    void bgMcpVs::run(){
      if(fpaOld != *fpa){
        drawLabel();
        drawVs();
        fpaOld = *fpa;
      }
      if(vsOld != *vs){
        drawVs();
        vsOld = *vs;
      }
      if(mgdOld != *mgd){
        drawVs();
        mgdOld = *mgd;
      }
      if(fpaOnOld != *fpaOn){
        drawVs();
        fpaOnOld = *fpaOn;
      }
    }

    void bgMcpVs::drawLabel(){
      disp.setTextDatum(0);disp.setTextColor(COLOUR_GREY);disp.setFreeFont(FF17);
      switch(*fpaOn){
        case 0:
          disp.drawString("FPA",x+19,y+24);
          disp.setTextColor(boeingAcntColour);disp.drawString("V/S",x+19,y+24);
        break;
        case 1:
          disp.drawString("V/S",x+19,y+24);
          disp.setTextColor(boeingAcntColour);disp.drawString("FPA",x+19,y+24);
        break;
        default:
          disp.drawString("ERR",x+19,y+24);
          disp.setTextColor(TFT_RED);disp.drawString("ERR",x+19,y+24);
        break;
      }
    }

    void bgMcpVs::drawVs(){
      disp.setTextDatum(2);disp.setFreeFont(SS2);
      String fcuVsDisp;
      String fcuVsDispOld;
      disp.setTextColor(TFT_BLACK);
      if(fpaOnOld == 0){
        if(mgdOld == 1){
          fcuVsDispOld = "";
        } else {
          if(vsOld == 0){
            fcuVsDispOld = "0000"; //fcu display 00 then 00oo
          } else {
            if(vsOld > 0){ //VS negative value
                fcuVsDispOld = "+" + String(vsOld);
            } else {
              fcuVsDispOld = vsOld;
            }
          }
        }
        disp.drawString(fcuVsDispOld,x+114,y+45);
      } else {
        if(mgdOld == 1){
          disp.drawString("",x+114,y+45);
          } else {
          if(fpaOld > 0){
            String fcuTemp = String(fpaOld);
            fcuVsDispOld = "+" + fcuTemp.substring(0,3);
          } else {
            fcuVsDispOld = String(fpaOld);
          }
          disp.drawString(fcuVsDispOld,x+114,y+45);
        }
      }
      disp.setTextColor(boeingAcntColour);
      if(*fpaOn == 0){
        if(*mgd == 1){
          fcuVsDisp = "";
        } else {
          if(*vs == 0){
            fcuVsDisp = "0000"; //fcu display 00 then 00oo
          } else {
            if(*vs > 0){ //VS negative value
              fcuVsDisp = "+" + String(*vs);
            } else {
              fcuVsDisp = *vs;
            }
          }
        }
        disp.drawString(fcuVsDisp,x+114,y+45);
      } else {
        if(*mgd == 1){
          disp.drawString("",x+114,y+45);
          } else {
          if(*fpa > 0){
            String fcuTemp = String(*fpa);
            fcuVsDisp = "+" + fcuTemp.substring(0,3);
          } else {
            fcuVsDisp = String(*fpa);
          }
          disp.drawString(fcuVsDisp,x+114,y+45);
        }
      }
    }

    abFmaModes::abFmaModes(int _x, int _y){
      x = _x;
      y = _y;
      extern int fmaVertMode;
      extern int fmaLatMode;
      extern int fmaSpdMode;
    }

    void abFmaModes::init(int *_latMode, int *_latModeArmed, int *_vertMode, int *_vertModeArmed, int *_vs, int *_fmaCruiseAltMode, int *_spdMode, int *_spdMach, int *_spdMsg, int *_flexTemp, int *_abVal, int *_exped){
      latMode = _latMode;
      latModeOld = *latMode;
      latModeArmed = _latModeArmed;
      vertMode = _vertMode;
      //vertModeOld = *vertMode;
      vertModeArmed = _vertModeArmed;
      //vertModeArmedOld = *vertModeArmed;
      spdMode = _spdMode;
      spdModeOld = *spdMode;
      spdMach = _spdMach;
      spdMsg = _spdMsg;
      flexTemp = _flexTemp;
      vs = _vs;
      fmaCruiseAltMode = _fmaCruiseAltMode;
      exped = _exped;
      if(*vertMode == 32 || *vertMode == 33 || *vertMode == 34){ //if it is LAND or ROLLOUT, combine lat/vert windows
        disp.drawLine(x+105,y,x+105,y+20,COLOUR_GREY);
        drawBox(3,true);
      } else {
        disp.drawLine(x+105,y,x+105,y+20,COLOUR_GREY);
        disp.drawLine(x+210,y,x+210,y+20,COLOUR_GREY);
        drawBox(1,false);
      }
      if(*vertModeArmed != 0){
        vertSecondActive = true;
        vertDispSecond = true;
        updateVertMode(vertDispSecond); //previously (1)
      } else {
        updateVertMode(vertDispSecond);
      }
      if(vertBoxActive){
        if(*vertMode != 32 || *vertMode != 33 || *vertMode != 34){
          //drawBox(1,true);
        } else {
          drawBox(3,true);
        }
      }
      if(*latMode != 0){
        updateLatMode(0);
      } else {
        if(*latModeArmed != 0){
          latDispSecond = true;
          updateLatMode(latDispSecond);//previously (1)
        }
      }
      if(latBoxActive){
        if(*vertMode != 32 || *vertMode != 33 || *vertMode != 34){
          //drawBox(2,false);
        }
      }
      if(*spdMode != 0){
        updateSpdMode();
      }
      if(spdBoxActive){
        drawBox(0,spdBoxActive);
      }
    }

    void abFmaModes::run(){
      /*if(latModeOld != *latMode){
        latTimer = millis();
        if(*latMode != 32 || *latMode != 33 || *latMode != 34){
          disp.drawLine(x+80,y,x+80,y,COLOUR_GREY);
          disp.drawLine(x+200,y,x+200,y,COLOUR_GREY);
        } else {
          disp.drawLine(x+80,y,x+80,y,COLOUR_GREY);
        }
        drawLatMode();
        latModeOld = *latMode;
      }*/
      /*if(spdModeOld != *spdMode){
        spdTimer = millis();
        drawSpdMode();
        spdModeOld = *spdMode;
      }
      if(millis() - latTimer > 10000 && millis() - latTimer < 10010){
        disp.drawRect(x+231,y+1,88,18,TFT_BLACK);
      }*/
      /*if(millis() - spdTimer > 10000 && millis() - spdTimer < 10010){
        disp.drawRect(x+5,y+1,94,18,TFT_BLACK);
      }*/
      loopVertMode();
      loopLatMode();
      loopSpdMode();
    }

    void abFmaModes::drawLatVert(int drawMode){
      disp.setTextDatum(1);disp.setFreeFont(A1);
      switch(drawMode){
        case 0: //VERT
          if(vertModeOld == 32 || vertModeOld == 33 || vertModeOld == 34){
            disp.fillRect(x+106,y+1,215,18,TFT_BLACK);
            disp.drawLine(x+210,y,x+210,y+20,COLOUR_GREY);
          } else {
            disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
          }
          disp.drawString(vertDisp,x+164,y+2,2);
        break;
        case 1: //LAT
          if(vertModeOld != 32 || vertModeOld != 33 || vertModeOld != 34){
            disp.fillRect(x+232,y+2,86,16,TFT_BLACK);
          }
          //updateVertMode(0); change to update lat mode
          drawLatMode();
        break;
        case 2: //COMB
          disp.fillRect(x+106,y+1,215,18,TFT_BLACK);
          disp.drawString(vertDisp,x+215,y+2,2);
        break;
        default: //COMB
          disp.fillRect(x+106,y+1,215,18,TFT_RED);
          disp.drawString("ERR",x+215,y+2,2);
        break;
      }
    }

    void abFmaModes::drawBox(int drawMode, bool draw){
      switch(drawMode){
        case 0: //SPD
        if(draw){
          disp.drawRect(x+5,y+1,94,18,TFT_WHITE);
        } else {
          disp.drawRect(x+5,y+1,94,18,TFT_BLACK);//spd box
        }
        break;
        case 1: //VERT
          if(draw){
            disp.drawRect(x+125,y+1,78,18,TFT_WHITE);
          } else {
            disp.drawRect(x+125,y+1,78,18,TFT_BLACK);//vert box
          }
        break;
        case 2: //LAT
          if(draw){
            disp.drawRect(x+236,y+1,78,18,TFT_WHITE);
          } else {
            disp.drawRect(x+236,y+1,78,18,TFT_BLACK);//lat box
          }
        break;
        case 3: //COMB
          if(draw){
            disp.drawRect(x+150,y+1,130,18,TFT_WHITE);
          } else {
            disp.drawRect(x+150,y+1,130,18,TFT_BLACK);//comb box
          }
        break;
        default:
          if(draw){
            disp.drawRect(x+150,y+1,130,18,TFT_RED);
          } else {
            disp.drawRect(x+150,y+1,130,18,TFT_RED);//comb box
          }
        break;
      }
    }

    void abFmaModes::loopSpdMode(){
      if(spdModeOld != *spdMode){
        updateSpdMode();
        spdModeOld = *spdMode;
      }
      if(spdBoxDraw){
        drawBox(0,spdBoxActive);
        spdBoxDraw = false;
      }
    }

    void abFmaModes::loopLatMode(){
      if(*latModeArmed != 0){ //LAT ARMED IF 0 THEN DON'T ACTIVE
        latSecondActive = true;
      } else {
        latSecondActive = false;
      }
      if(latModeArmedOld != *latModeArmed){ //LAT ARMED ON CHANGE
        delay(100);
        if(*latModeArmed != 0){
          latTimerFlip = millis();
          latDispSecond = false;
          latBoxDraw = true;
          updateLatMode(true);
        } else {
          latDispSecond = false;
          updateLatMode(latDispSecond);
        }
        latModeArmedOld = *latModeArmed;
      }
      if(latModeOld != *latMode){
        latDispSecond = false;
        //updateVertMode(vertDispSecond);//resets display string, triggers redraw
        latTimer = millis();
        //vertDisp = vertMain;
        if(*latMode == 32 || *latMode == 33 || *latMode == 34){
          updateLatMode(latDispSecond);
        } else {
          updateLatMode(latDispSecond);
        }
        latModeOld = *latMode;
      }
      if(latBoxDraw){
        if(*latMode != 32 || *latMode != 33 || *latMode != 34){
            if(latBoxActive){
              drawBox(2,true);
            } else {
              drawBox(2,false);
            }
          }
          latBoxDraw = false;
        }
      if(latSecondActive && millis() - latTimerFlip > 2000){ //TIMER IF BOTH ACTIVE
        latTimerFlip = millis();
        if(latDispSecond == true){
          updateLatMode(latDispSecond);
          drawBox(2,false);
          latDispSecond = false;
        } else {
          updateLatMode(latDispSecond);
          if(latBoxActive){
            drawBox(2,true);
          }
          latDispSecond = true;
        }
      }
    }

    void abFmaModes::loopVertMode(){
      /*if(*vertMode == 32 || *vertMode == 33 || *vertMode == 34 ){ //ACTIVATE COMBINED DISP FOR LANDING
        combDispActive = true;
      } else {
        combDispActive = false;
      }*/
      if(*vertModeArmed != 0){ //VERT ARMED IF 0 THEN DON'T ACTIVE
        vertSecondActive = true;
      } else {
        vertSecondActive = false;
      }
      if(vertModeArmedOld != *vertModeArmed){ //VERT ARMED ON CHANGE
        if(*vertModeArmed != 0){
          vertTimerFlip = millis();
          if(vertModeOld != *vertMode){
            vertDispSecond = false;
          } else {
            vertDispSecond = true;
            updateVertMode(vertDispSecond);
            vertBoxDraw = false;
          }
          vertBoxActive = false;
          //drawLatVert(0);
          //vertDisp = vertSecond;
        } else {
          vertDispSecond = false;
          vertSecondActive = false;
          updateVertMode(vertDispSecond);
        }
        vertModeArmedOld = *vertModeArmed;
      }
      if(vertModeOld != *vertMode){
        vertDispSecond = false;
        vertTimer = millis();
        if(*vertMode == 32 || *vertMode == 33 || *vertMode == 34){
          updateVertMode(vertDispSecond);
        } else {
          updateVertMode(vertDispSecond);
        }
        vertModeOld = *vertMode;
      }
    if(vertBoxDraw){
      if(!combDispActive){
        if(vertBoxActive){
          if(vertDispSecond == true){
            drawBox(1,false);
          } else {
            drawBox(1,true);
          }
        } else {
          drawBox(1,false);
        }
      } else {
        if(vertBoxActive){
          drawBox(3,true);
        } else {
          drawBox(3,false);
        }
      }
      vertBoxDraw = true;
    }
    if(vertSecondActive && millis() - vertTimerFlip > 2000){ //TIMER IF BOTH ACTIVE
      vertTimerFlip = millis();
      if(vertDispSecond == true){
        updateVertMode(vertDispSecond);
        vertBoxDraw = true;
        vertDispSecond = false;
      } else {
        if(vertBoxActive){
          drawBox(1,true);
        }
        vertBoxDraw = true;
        updateVertMode(vertDispSecond);
        vertDispSecond = true;
      }
    }
      
    }

    void abFmaModes::testVertMode(int interval, int interval2){
      int currentMillis = millis();
      static int main = 0;
      static int second = 0;
      static int mainTick;
      static int secondTick = 500;
      int values[] = {10,11,12,13,14,15,20,21,22,23,24,30,31,32,33,34,40,41,50};
      int values2[] = {0,1,2,3,4,5,6,7,16,17};
      if(currentMillis - mainTick > interval){
        mainTick = currentMillis;
        main++;
        if(main == 20){
          main = 0;
        }
        *vertMode = values[main];
        Serial.print("vert armed ");
        Serial.print(vertMain);
        Serial.println(*vertMode);
      }
      if(currentMillis - secondTick > interval2){
        secondTick = currentMillis;
        second++;
        if(second == 11){
          second = 0;
        }
        *vertModeArmed = values2[second];
        Serial.print("vert mode ");
        Serial.print(vertSecond);
        Serial.println(*vertModeArmed);
      }
    }

    void abFmaModes::updateLatMode(bool second){
      disp.fillRect(x+237,y+2,76,16,TFT_BLACK);
      disp.setTextDatum(1);disp.setFreeFont(A1);
      if(second == 0){
        disp.setTextColor(TFT_GREEN);
        switch(*latMode){
          case 0:
          break;
          case 10:
            disp.drawString("HDG",x+275,y+2,2);
          break;
          case 11:
            disp.drawString("TRACK",x+275,y+2,2);
          break;
          case 20:
            disp.drawString("NAV",x+275,y+2,2);
          break;
          case 30:
            disp.drawString("LOC*",x+275,y+2,2);
          break;
          case 31:
            disp.drawString("LOC",x+275,y+2,2);
          break;
          case 40:
            disp.drawString("RWY",x+275,y+2,2);
          break;
          case 41:
            disp.drawString("RWY TRK",x+275,y+2,2);
          break;
          case 50:
            disp.drawString("GA TRK",x+275,y+2,2);
          break;
          default:
            disp.drawString("ERR",x+275,y+2,2);
          break;
        }
      } 
      if(second == 1){
        disp.setTextColor(TFT_CYAN);
        switch(*latModeArmed){
          case 1:
          disp.drawString("NAV",x+275,y+2,2);
          break;
          case 2:
          disp.drawString("LOC",x+275,y+2,2);
          break;
          default:
          disp.drawString("ERR",x+275,y+2,2);
          break;
        }
      }
    }

    void abFmaModes::drawLatMode(){
      disp.fillRect(x+232,y+2,86,16,TFT_BLACK);
      disp.setTextColor(TFT_GREEN);
      switch(*latMode){
        case 0:
        break;
        case 10:
          disp.drawRect(x+231,y+1,88,18,TFT_WHITE);
          latMain = "HDG";
        break;
        case 11:
          disp.drawRect(x+231,y+1,88,18,TFT_WHITE);
          latMain = "TRACK";
        break;
        case 20:
          disp.drawRect(x+231,y+1,88,18,TFT_WHITE);
          latMain = "NAV";
        break;
        case 30:
          disp.drawRect(x+231,y+1,88,18,TFT_WHITE);
          latMain = "LOC*";
        break;
        case 31:
          disp.drawRect(x+231,y+1,88,18,TFT_WHITE);
          latMain = "LOC";
        break;
        case 40:
          disp.drawRect(x+231,y+1,88,18,TFT_WHITE);
          latMain = "RWY";
        break;
        case 41:
          disp.drawRect(x+231,y+1,88,18,TFT_WHITE);
          latMain = "RWY TRK";
        break;
        case 50:
          disp.drawRect(x+231,y+1,88,18,TFT_WHITE);
          latMain = "GA TRK";
        break;
        default:
          disp.drawRect(x+231,y+1,88,18,TFT_RED);
          latMain = "ERR";
        break;
      }
      switch(*latModeArmed){
        case 0:
          latSecond = "NAV";
        break;
        case 1:
          latSecond = "LOC";
        break;
        default:
          latSecond = "ERR";
        break;
      }
      /*if(second){
        latDisp = latSecond;
      } else {
        latDisp = latMain;
      }*/
      latDisp = latMain;
      disp.setTextDatum(1);disp.setFreeFont(A1);
      disp.drawString(latDisp,x+275,y+2,2);
    }

    void abFmaModes::updateVertMode(bool second){
      disp.setTextDatum(1);disp.setFreeFont(A1);
      if(second == 0){
        disp.setTextColor(TFT_GREEN);
        if(*vertMode != 32 || *vertMode != 33 || *vertMode != 34){
          disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
        } else {
          disp.fillRect(x+106,y+1,215,18,TFT_BLACK);
          disp.drawLine(x+210,y,x+210,y+20,COLOUR_GREY);
        }
        switch(*vertMode){
          case 0:
            if(*fmaCruiseAltMode != 0){
                disp.drawString("ALT CRZ",x+164,y+2,2);
              } else {
                vertDisp = "";
                disp.drawString("",x+164,y+2,2);
              }
          break;
          case 8:
              disp.drawString("ALT",x+164,y+2,2);
          break;
          case 10:
            if(*fmaCruiseAltMode != 0){
              disp.drawString("ALT CRZ",x+164,y+2,2);
            } else {
              disp.drawString("ALT",x+164,y+2,2);
            }
          break;
          case 11:
            disp.drawString("ALT*",x+164,y+2,2);
          break;
          case 12:
            if(*exped == 1){
              disp.drawString("EXP CLB",x+164,y+2,2);
            } else {
              disp.drawString("OP CLB",x+164,y+2,2);
            }
          break;
          case 13:
          if(*exped == 1){
            disp.drawString("EXP DES",x+164,y+2,2);
          } else {
            disp.drawString("OP DES",x+164,y+2,2);
          }
          break;
          case 14:
            {
            vertDisp = "V/S";
            disp.drawString("V/S",x+139,y+2,2);
            disp.setTextColor(TFT_CYAN);
            if(*vs >= 0){
              String vsplus = "+";
              String vsString = vsplus + *vs;
              disp.drawString(vsString,x+179,y+2,2);
            } else {
              disp.drawString(String(*vs),x+179,y+2,2); //- is included in negative value
            }
            }
          break;
          case 15:
            vertDisp = "FPA";
            disp.drawString("FPA",x+164,y+2,2);
          break;
          case 20:
            vertDisp = "ALT CST*";
            disp.drawString("ALT CST*",x+164,y+2,2);
          break;
          case 21:
            vertDisp = "ALT*";
            disp.drawString("ALT*",x+164,y+2,2);
          break;
          case 22:
            vertDisp = "CLB";
            disp.drawString("CLB",x+164,y+2,2);
          break;
          case 23:
            vertDisp = "DES";
            disp.drawString("DES",x+164,y+2,2);
          break;
          case 24:
            vertDisp = "FINAL APP";
            disp.drawString("FINAL APP",x+164,y+2,2);
          break;
          case 30:
            vertDisp = "G/S*";
            disp.drawString("G/S*",x+164,y+2,2);
          break;
          case 31:
            vertDisp = "G/S";
            disp.drawString("G/S",x+164,y+2,2);
          break;
          case 32:
            vertDisp = "LAND";
            disp.drawString("LAND",x+210,y+2,2);
          break;
          case 33:
            vertDisp = "FLARE";
            disp.drawString("FLARE",x+210,y+2,2);
          break;
          case 34:
            vertDisp = "ROLL OUT";
            disp.drawString("ROLL OUT",x+210,y+2,2);
          break;
          case 40:
            vertDisp = "SRS";
            disp.drawString("SRS",x+164,y+2,2);
          break;
          case 41:
            vertDisp = "SRS";
            disp.drawString("SRS",x+164,y+2,2);
          break;
          case 50:
            vertDisp = "TCAS";
            disp.drawString("TCAS",x+164,y+2,2);
          break;
          default:
            vertDisp = "ERR";
            disp.drawString("ERR",x+164,y+2,2);
          break;
        }
      }
      if(second == 1){
        disp.setTextColor(TFT_CYAN);
        switch(*vertModeArmed){
          case 0:
            disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
            vertDisp = "";
            disp.drawString("",x+164,y+2,2);
          break;
          case 1:
            disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
            vertDisp = "ALT";
            disp.drawString("ALT",x+164,y+2,2);
          break;
          case 2:
            disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
            disp.setTextColor(TFT_MAGENTA);
            vertDisp = "ALT CST";
            disp.drawString("ALT",x+164,y+2,2);
          break;
          case 3:
            disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
            vertDisp = "CLB";
            disp.drawString("CLB",x+164,y+2,2);
          break;
          case 4:
            disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
            vertDisp = "CLB";
            disp.drawString("CLB",x+164,y+2,2);
          break;
          case 5:
            disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
            vertDisp = "CLB";
            disp.drawString("CLB",x+164,y+2,2);
          break;
          case 6:
            disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
            vertDisp = "FINAL";
            disp.drawString("FINAL",x+164,y+2,2);
          break;
          case 7:
            disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
            vertDisp = "TCAS";
            disp.drawString("TCAS",x+164,y+2,2);
          break;
          case 16:
            disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
            vertDisp = "G/S";
            disp.drawString("G/S",x+164,y+2,2);
          break;
          case 17:
            disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
            vertDisp = "ALT G/S";
            disp.drawString("ALT G/S",x+164,y+2,2);
          break;
          default:
            disp.fillRect(x+126,y+2,76,16,TFT_BLACK);
            vertDisp = "ERR";
            disp.drawString("ERR",x+164,y+2,2);
          break;
        }
      }
    }
    
    void abFmaModes::updateSpdMode(){
      disp.fillRect(x+6,y+2,92,16,TFT_BLACK);
      disp.setTextDatum(1);disp.setFreeFont(A1);disp.setTextColor(TFT_GREEN);
      switch(*spdMode){
        case 0:
          if(*fmaCruiseAltMode != 0 && *fmaCruiseAltMode != 7){
            if(*spdMach){
              disp.drawString("MACH",x+52,y+2,2);
            } else {
              disp.drawString("SPD",x+52,y+2,2);
            }
          }
        case 1:
          disp.setTextColor(TFT_WHITE);
          disp.drawString("M.TOGA",x+52,y+2,2);
        break;
        case 2:
          disp.setTextColor(TFT_WHITE);
          disp.drawString("M.GA",x+52,y+2,2);
        break;
        case 3:
          disp.setTextColor(TFT_WHITE);
          disp.setTextDatum(0);
          disp.drawString("MAN FLEX",x+8,y+2,2);
          disp.setTextDatum(2);disp.setTextColor(TFT_CYAN);
          if(flexTemp > 0){
            flexPos = "+";
          } else {
            flexPos = "-";
          }
          flexTempPrint = flexPos + *flexTemp;
          disp.drawString(flexTempPrint,x+96,y+2,2);
        break;
        case 4:
          disp.setTextColor(TFT_WHITE);
          disp.drawString("M.DTO",x+52,y+2,2);
        break;
        case 5:
          disp.setTextColor(TFT_WHITE);
          disp.drawString("M.MCT",x+52,y+2,2);
        break;
        case 6:
          disp.setTextColor(TFT_WHITE);
          disp.drawString("M.THR",x+52,y+2,2);
        break;
        case 7:
          disp.drawString("SPEED",x+52,y+2,2);
        break;
        case 8:
          disp.drawString("MACH",x+52,y+2,2);
        break;
        case 9:
          disp.drawString("THR MCT",x+52,y+2,2);
        break;
        case 10:
          disp.drawString("THR CLB",x+52,y+2,2);
        break;
        case 11:
          disp.drawString("THR LVR",x+52,y+2,2);
        break;
        case 12:
          disp.drawString("THR IDLE",x+52,y+2,2);
        break;
        case 13:
          disp.drawString("A.FLOOR",x+52,y+2,2);
        break;
        case 14:
          disp.drawString("TOGA LK",x+52,y+2,2);
        break;
        default:
          disp.drawString("ERR",x+52,y+2,2);
        break;
        //limit type 1 clb 3 flex 2 mct 4 TOGA 5 reverse
      }
    }

    efisBaroA380::efisBaroA380(int _x, int _y){
      x = _x;
      y = _y;
    }

    void efisBaroA380::init(int* _std, int* _unit, float* _standby, int* _qnhHpa, float* _qnhHg){
      std = _std;
      unit = _unit;
      standby = _standby;
      qnhHpa = _qnhHpa;
      qnhHg = _qnhHg;
      type = 1;
      //stdOld = *std;
      //unitOld = *unit;
      //standbyOld = *standby;
      //qnhHpaOld = *qnhHpa;
      //qnhHgOld = *qnhHg;
      drawLabel();
      drawVal();
      if(*standby != 0){
        drawStandby();
      }
      drawUnit();
    }
    
    void efisBaroA380::init(int* _std, int* _unit, int* _qnhHpa, float* _qnhHg){
      std = _std;
      unit = _unit;
      qnhHpa = _qnhHpa;
      qnhHg = _qnhHg;
      type = 0;
      drawLabel();
      drawVal();
      drawUnit();
    }

    void efisBaroA380::run(){
      if(qnhHgOld != *qnhHg){
        if(*unit == 0 && *std == 0){
            drawVal();
        }
        qnhHgOld = *qnhHg;
      }
      if(qnhHpaOld != *qnhHpa){
        if(*unit == 1 && *std == 0){
            drawVal();
        }
        qnhHpaOld = *qnhHpa;
      }
      /*if(*unit == 0){
        if(stdOld != *std || qnhHgOld != *qnhHg){
          if(*std == 0){
            drawVal();
          }
          qnhHgOld = *qnhHg;
        }
      } else {
        if(stdOld != *std || qnhHpaOld != *qnhHpa){
          if(*std == 0){
            drawVal();
          }
          qnhHpaOld = *qnhHpa;
        }
      }*/
      if(stdOld != *std){
        drawLabel();
        if(qnhHpaOld == *qnhHpa || qnhHgOld == *qnhHg){
          drawVal();
        }
        stdOld = *std;
      }
      if(standbyOld != *standby){
        drawStandby();
        standbyOld = *standby;
      }
      if(unitOld != *unit){
        drawUnit();
        unitOld = *unit;
      }
    }

    void efisBaroA380::drawLabel(){
      disp.setTextColor(TFT_BLACK); disp.setFreeFont(FF17); disp.setTextSize(1); disp.setTextDatum(0);
      //disp.fillRect(x,y,40,25,TFT_BLACK);
      if(stdOld == 1){
        disp.drawString("",x,y);
      } else {
        disp.drawString("QNH",x,y);
      }
      disp.setTextColor(TFT_ORANGE);
      if(*std == 1){
        disp.drawString("",x,y);
      } else {
        disp.drawString("QNH",x,y);
      }
    }

    void efisBaroA380::drawVal(){
      disp.setTextColor(TFT_BLACK); disp.setFreeFont(SS1); disp.setTextDatum(0);
      //disp.fillRect(x,y+25,86,35,TFT_BLACK);
      if(stdOld == 1){
        disp.drawString("Std",x,y+25);
      } else {
        if(unitOld == 1){
          String qnhHpaStr = String(int(qnhHpaOld));
          //disp.drawFloat(qnhValDisp,0,20,65);
          if(qnhHpaOld < 1000){
            String qnhValDispOld = "0" + String(int(qnhHpaOld));
            disp.drawString(qnhValDispOld,x,y+25);
          } else {
            disp.drawFloat(qnhHpaOld,0,x,y+25);
          }
        } else {
          disp.drawFloat(qnhHgOld,2,x,y+25);
        }
      }
      disp.setTextColor(TFT_ORANGE);
      if(*std == 1){
        disp.drawString("Std",x,y+25);
      } else {
        if(*unit == 1){
          String qnhHpaStr = String(int(*qnhHpa));
          //disp.drawFloat(qnhValDisp,0,20,65);
          if(*qnhHpa < 1000){
            String qnhValDisp = "0" + String(int(*qnhHpa));
            disp.drawString(qnhValDisp,x,y+25);
          } else {
            disp.drawFloat(*qnhHpa,0,x,y+25);
          }
        } else {
          disp.drawFloat(*qnhHg,2,x,y+25);
        }
      }
    }
    
    void efisBaroA380::drawStandby(){
      disp.setTextDatum(2);
      disp.setTextColor(TFT_BLACK);
      if(unitOld == 1){
        String standbyStrOld = String(int(standbyOld));
        int standbyIntOld = int(standbyOld);
        //disp.drawFloat(qnhValDisp,0,20,65);
        if(standbyOld < 1000){
          String qnhValDispOld = "0" + String(standbyIntOld);
          disp.drawString(qnhValDispOld,x+80,y+70,2);
        } else {
          String qnhValDispOld = String(standbyIntOld);
          disp.drawString(qnhValDispOld,x+80,y+70,2);
          //disp.drawNumber(standbyIntOld,x+70,y+65,2);
        }
      } else {
        disp.drawFloat(standbyOld,2,x+80,y+70,2);
      }
      disp.setTextColor(TFT_WHITE);
      if(*standby != 0){
        if(*unit == 1){
          String standbyStr = String(int(*standby));
          int standbyInt = int(*standby);
          //disp.drawFloat(qnhValDisp,0,20,65);
          if(*standby < 1000){
            String qnhValDisp = "0" + String(standbyInt);
            disp.drawString(qnhValDisp,x+80,y+70,2);
          } else {
            String qnhValDisp = String(standbyInt);
            disp.drawString(qnhValDisp,x+80,y+70,2);
            //disp.drawNumber(standbyInt,x+70,y+65,2);
          }
        } else {
          disp.drawFloat(*standby,2,x+80,y+70,2);
        }
      }
    }

    void efisBaroA380::drawUnit(){
      disp.drawRect(x,y+69,33,18,COLOUR_GREY);
      disp.setTextDatum(1);
      disp.setTextColor(TFT_BLACK);
      if(unitOld == 0){
        disp.drawString("inHg",x+16,y+70,2);
      } else {
        disp.drawString("hPa",x+16,y+70,2);
      }
      disp.setTextColor(COLOUR_GREY);
      if(*unit == 1){
        disp.drawString("hPa",x+16,y+70,2);
      } else {
        disp.drawString("inHg",x+16,y+70,2);
      }
    }
    
  //FCU Speed Window
    void abFcuSpdInit(int _x, int _y, float *_val, int *_label, int *_mgd){
      int _labelOld;
      float _valOld;
      abFcuSpdLabel(_x,_y,*_label,_labelOld);
      abFcuSpdVal(_x,_y,*_val,_valOld,*_label,_labelOld);
      if(1 == *_mgd){
          disp.fillCircle(_x+125,_y+64,6,TFT_ORANGE);
        } else {
          disp.fillCircle(_x+125,_y+64,6,TFT_BLACK);
        }
    }
    
    void abFcuSpd(int _x, int _y, float *_val, int *_label, int *_mgd){
      static float _valOld;
      static int _labelOld;
      static int _mgdOld;
      if(_labelOld != *_label){
        abFcuSpdLabel(_x,_y,*_label,_labelOld);
        _labelOld = *_label;
      }
      if(_valOld != *_val){
        abFcuSpdVal(_x,_y,*_val,_valOld,*_label,_labelOld);
      _valOld = *_val;
      }
      if(_mgdOld != *_mgd){
        if(1 == *_mgd){
          disp.fillCircle(_x+125,_y+64,6,TFT_ORANGE);
        } else {
          disp.fillCircle(_x+125,_y+64,6,TFT_BLACK);
        }
        _mgdOld = *_mgd;
      }
    }

    void abFcuSpdLabel(int _x, int _y, int _label, int labelOld){
      disp.setTextDatum(0);disp.setTextColor(COLOUR_GREY); disp.setFreeFont(FF17);disp.setTextSize(1);
          switch(_label){
            case 0:
              disp.drawString("MACH",_x+60,_y+24);
              disp.setTextColor(TFT_ORANGE);disp.drawString("SPD",_x+19,_y+24);
            break;
            case 1:
              disp.drawString("SPD",_x+19,_y+24);
              disp.setTextColor(TFT_ORANGE);disp.drawString("MACH",_x+60,_y+24);
            break;
            default:
              disp.drawString("ERR",_x+19,_y+24);
              disp.setTextColor(TFT_RED);disp.drawString("ERR",_x+60,_y+24);
            break;
          }
    }

    void abFcuSpdVal(int _x, int _y, float _val, float _valOld, int _label, int _labelOld){
      disp.setFreeFont(SS2);disp.setTextDatum(0);
      disp.setTextColor(TFT_BLACK);
      if(_valOld == -1){
        if(_labelOld == 0){
          disp.drawString("---",_x+23,_y+44);
        } else {
          disp.drawString("-.--",_x+23,_y+44);
          }
        } else {
          if(_valOld < 1){
            disp.drawFloat(_valOld,2,_x+23,_y+44);
          }
          if(_valOld > 1){
            disp.drawFloat(_valOld,0,_x+23,_y+44);
          }
        }
      disp.setTextColor(TFT_ORANGE);
      if(_val == -1){
        if(_label == 0){
          disp.drawString("---",_x+23,_y+44);
        } else {
          disp.drawString("-.--",_x+23,_y+44);
          }
        } else {
          if(_val < 1){
            disp.drawFloat(_val,2,_x+23,_y+44);
          }
          if(_val > 1){
            disp.drawFloat(_val,0,_x+23,_y+44);
          }
        }
    }

  //FCU Altitude Window
    void abFcuAltInit(int _x, int _y, int *_val, int *_inc, int *_mgd){
      static int valOld;
      disp.setTextColor(TFT_ORANGE); disp.setFreeFont(FF17);disp.setTextDatum(6);
      disp.drawString("ALT",_x+19,_y+44);
      abFcuAltVal(_x, _y, *_val, valOld);
      abFcuAltInc(_x, _y, *_inc);
      abFcuAltMgd(_x,_y,*_mgd);
    }

    void abFcuAlt(int _x, int _y, int *_val, int *_inc, int *_mgd){
      static int _valOld;
      static int _incOld;
      static int _mgdOld;
      if(_valOld != *_val){
        abFcuAltVal(_x, _y, *_val, _valOld);
        _valOld = *_val;
      }
      if(_incOld != *_inc){
        abFcuAltInc(_x, _y, *_inc);
        _incOld = *_inc;
      }
      if(_mgdOld != *_mgd){
        abFcuAltMgd(_x,_y,*_mgd);
        _mgdOld = *_mgd;
      }
    }

    void abFcuAltVal(int _x, int _y, int _val, int _valOld){
      String fcuAltDisp;
      String fcuAltDispOld;
      if(_val > 9999){
        fcuAltDisp = String(_val);
      } else {
        if(_val > 999){
          fcuAltDisp = "0" + String(_val);
        } else {
          fcuAltDisp = "00" + String(_val);
        }
      }
      if(_valOld > 9999){
        fcuAltDispOld = String(_valOld);
      } else {
        if(_valOld > 999){
          fcuAltDispOld = "0" + String(_valOld);
        } else {
          fcuAltDispOld = "00" + String(_valOld);
        }
      }
      disp.setFreeFont(SS2);disp.setTextDatum(0);
      disp.setTextColor(TFT_BLACK);disp.drawString(fcuAltDispOld,_x+20,_y+45);
      disp.setTextColor(TFT_ORANGE);disp.drawString(fcuAltDisp,_x+20,_y+45);
    }

    void abFcuAltInc(int _x, int _y, int _inc){
      disp.setTextDatum(0);
      switch(_inc){
        case 100:
          disp.drawRect(_x+19,_y+86,29,18,TFT_WHITE);//100
          disp.drawRect(_x+54,_y+86,39,18,COLOUR_GREY);//1000
          disp.setTextColor(TFT_WHITE);disp.drawString("100",_x+21,_y+87,2);
          disp.setTextColor(COLOUR_GREY);disp.drawString("1000",_x+57,_y+87,2);
        break;
        case 1000:
          disp.drawRect(_x+19,_y+86,29,18,COLOUR_GREY);//100
          disp.drawRect(_x+54,_y+86,39,18,TFT_WHITE);//1000
          disp.setTextColor(COLOUR_GREY);disp.drawString("100",_x+21,_y+87,2);
          disp.setTextColor(TFT_WHITE);disp.drawString("1000",_x+57,_y+87,2);
        break;
        default:
          disp.drawRect(_x+19,_y+86,29,18,TFT_RED);//100
          disp.drawRect(_x+54,_y+86,39,18,TFT_RED);//1000
          disp.setTextColor(TFT_RED);disp.drawString("ERR",_x+21,_y+87,2);
          disp.setTextColor(TFT_RED);disp.drawString("ERR",_x+57,_y+87,2);
        break;
      }
    }

    void abFcuAltMgd(int _x, int _y, int _mgd){
      disp.setTextColor(TFT_ORANGE);disp.setTextDatum(6);disp.setFreeFont(FF17);
      if(_mgd == 1){
        disp.fillCircle(_x+135,_y+64,6,TFT_ORANGE);
        disp.drawString("LVL/CH",_x+84,_y+44);
        } else {
          disp.fillCircle(_x+127,_y+64,6,TFT_BLACK);
          disp.setTextColor(TFT_BLACK);
          disp.drawString("LVL/CH",_x+84,_y+44);
            //disp.drawLine(120,55,136,55,TFT_ORANGE);
            //disp.drawLine(_x+127,_y+39,_x+127,_y+59,TFT_BLACK);
            disp.setTextColor(TFT_ORANGE);
        }
    }
  
  //FCU VS Window

    void abFcuVsInit(int _x, int _y, int *_val, int *_label, int *_managed){
      static int _managedOld;
      static int _valOld;
      abFcuVsLabel(_x, _y, *_label);
      abFcuVsVal(_x, _y, *_val, _valOld, *_managed, _managedOld);
    }

    void abFcuVs(int _x, int _y, int *_val, int *_label, int *_managed){
      static int _valOld;
      static int _labelOld;
      static int _managedOld;
      if(_labelOld != *_label){
        abFcuVsLabel(_x, _y, *_label);
        _labelOld = *_label;
      }
      if(_valOld != *_val || _managedOld != *_managed){
        abFcuVsVal(_x, _y, *_val, _valOld, *_managed, _managedOld);
        _valOld = *_val;
        _managedOld = *_managed;
      }
    }

    void abFcuVsLabel(int _x, int _y, int _label){
      disp.setTextDatum(0);disp.setTextColor(COLOUR_GREY);disp.setFreeFont(FF17);
      switch(_label){
        case 0:
          disp.drawString("FPA",_x+54,_y+24);
          disp.setTextColor(TFT_ORANGE);disp.drawString("V/S",_x+19,_y+24);
        break;
        case 1:
          disp.drawString("V/S",_x+19,_y+24);
          disp.setTextColor(TFT_ORANGE);disp.drawString("FPA",_x+54,_y+24);
        break;
        default:
          disp.drawString("ERR",_x+19,_y+24);
          disp.setTextColor(TFT_RED);disp.drawString("ERR",_x+54,_y+24);
        break;
      }
    }

    void abFcuVsVal(int _x, int _y, int _val, int _valOld, int _managed, int _managedOld){
      disp.setTextDatum(0);disp.setFreeFont(SS2);
      String fcuVsDisp;
      String fcuVsDispOld;
      if(_managed == 1){
        fcuVsDisp = "-----";
        } else {
        if(_val == 0){
          fcuVsDisp = "+00oo";
        }
        if(_val < 0){
          if(_val > 1){
            fcuVsDisp = String(_val);
          } else {
            if(_val < -999){
              fcuVsDisp = "-" + String(_val-_val*2);
            } else {
              fcuVsDisp = "-0" + String(_val-_val*2);
            }
          }
          } else {
            if(_val > 999){
              fcuVsDisp = "+" + String(_val);
            } else {
              fcuVsDisp = "+0" + String(_val);
            }
          }
      }
      if(_managedOld == 1){
        fcuVsDispOld = "-----";
      } else {
        if(_valOld == 0){
          fcuVsDispOld = "+00oo";
        }
        if(_valOld < 0){
          if(_valOld < -999){
            fcuVsDispOld = "-" + String(_valOld-_valOld*2);
          } else {
            fcuVsDispOld = "-0" + String(_valOld-_valOld*2);
          }
        } else {
          if(_valOld > 999){
            fcuVsDispOld = "+" + String(_valOld);
          } else {
            fcuVsDispOld = "+0" + String(_valOld);
          }
        }
      }
      disp.setTextColor(TFT_BLACK);disp.drawString(fcuVsDispOld,_x+19,_y+45);
      disp.setTextColor(TFT_ORANGE);disp.drawString(fcuVsDisp,_x+19,_y+45);
    }

//STATBAR STUFF
  void drawZuluTime(int x, int y, String *time, String *timeOld, int *timeMillis){
    disp.setTextDatum(0);
    if(*timeOld != *time){
      disp.setTextColor(TFT_BLACK);disp.drawString(*timeOld,x,y,2);
      disp.setTextColor(TFT_WHITE);disp.drawString(*time,x,y,2);
      *timeMillis = millis();
      *timeOld = *time;
    }
  }
  
  //spoilers
    void spoilersDrawInit(int x, int y, bool arm, float val, int left, int right){
      int drawVal;
      disp.setFreeFont(A1);disp.setTextColor(COLOUR_GREY);disp.setTextDatum(0);
      disp.drawString("S",x,y+1);
      switch(arm){
        case 0:
          disp.drawRect(x+6,y,38,8,COLOUR_GREY);
          disp.fillRect(x+7,y+1,36,6,TFT_BLACK);
        break;
        case 1:
          disp.fillRect(x+7,y+1,36,6,TFT_BLACK);
          disp.drawRect(x+6,y,38,8,TFT_GREEN);
        break;
      }
      if(1 == arm){
        drawVal = 0;
        if(left > 20){
          disp.fillTriangle(x+14,y+6,x+19,y+1,x+24,y+6,TFT_GREEN);
        }
        if(right > 20){
          disp.fillTriangle(x+27,y+6,x+32,y+1,x+37,y+6,TFT_GREEN);
        }
      } else {
        drawVal = drawValCalc(val);
          disp.fillRect(x+7,y+1,36,6,TFT_BLACK);
          disp.fillRect(x+7,y+1,drawVal,6,TFT_WHITE);
      }
    }

    void spoilersDraw(int x, int y, bool arm, float val, int left, int right){
      static int drawVal;
      static int armOld;
      static int valOld;
      static int leftOld;
      static int rightOld;

      if(armOld != arm){
        switch(arm){
          case 0:
            disp.drawRect(x+6,y,38,8,COLOUR_GREY);
            disp.fillRect(x+7,y+1,36,6,TFT_BLACK);
          break;
          case 1:
            disp.fillRect(x+7,y+1,36,6,TFT_BLACK);
            disp.drawRect(x+6,y,38,8,TFT_GREEN);
          break;
          default:
            disp.fillRect(x+7,y+1,36,6,TFT_RED);
            disp.drawRect(x+6,y,38,8,TFT_RED);
          break;
        }
        armOld = arm;
      }
      if(1 == arm){
        drawVal = 0;
        if(1 == left){
          disp.fillTriangle(x+14,y+6,x+19,y+1,x+24,y+6,TFT_GREEN);
        }
        if(1 == right){
          disp.fillTriangle(x+27,y+6,x+32,y+1,x+37,y+6,TFT_GREEN);
        }
      } else {
        drawVal = drawValCalc(val);
        if(valOld != val){
          disp.fillRect(x+7,y+1,36,6,TFT_BLACK);
          disp.fillRect(x+7,y+1,drawVal,6,TFT_WHITE);
          valOld = val;
        }
      }
    }

    int drawValCalc(float x){
      if(x > 0.9){
          return 36;
        } else {
          return (int(x*37));
        }
        if(x < 2){
          return 0;
        }
    }

  //autobrake
    void abAutobrakeInit(int x, int y, int val,int decel){
      abAutobrakeDraw(x,y,val,decel);
    }

    void abAutobrake(int x, int y, int val, int decel){
      static int valOld;
      static int decelOld;
      if(valOld != val){
        abAutobrakeDraw(x,y,val,decel);
      valOld = val;
      }
      if(decelOld != decel){
        abAutobrakeDraw(x,y,val,decel);
      }
    }

    void abAutobrakeDraw(int x, int y, int val, int decel){
      disp.setTextDatum(7);disp.setTextColor(TFT_CYAN);
      disp.fillRect(x,y,16,16,TFT_BLACK);
        switch(val){
          case 1:
            disp.drawRoundRect(x,y,16,16,1,TFT_CYAN);
            disp.drawString("L",x+8,y+16,2);
          case 2:
            disp.drawRoundRect(x,y,16,16,1,TFT_CYAN);
            disp.drawString("M",x+8,y+16,2);
          break;
          case 3:
            disp.drawRoundRect(x,y,16,16,1,TFT_CYAN);
            disp.drawString("R",x+8,y+16,2);
          break;
        }
      if(decel){
        disp.setTextColor(TFT_BLACK);
        switch(val){
          case 1:
            disp.fillRoundRect(x,y,16,16,1,TFT_GREEN);
            disp.drawString("L",x+8,y+16,2);
          case 2:
            disp.fillRoundRect(x,y,16,16,1,TFT_GREEN);
            disp.drawString("M",x+8,y+16,2);
          break;
          case 3:
            disp.fillRoundRect(x,y,16,16,1,TFT_GREEN);
            disp.drawString("R",x+8,y+16,2);
          break;
        }
      }
    }

  //flaps
  
    void abDrawFlapsInit(int x, int y, int val){
      static int bar;
      static int valOld;
      disp.setFreeFont(A1);disp.setTextColor(COLOUR_GREY);disp.setTextDatum(0);
      disp.drawString("F",x,y+1);
      disp.drawRect(x+6,y,38,8,COLOUR_GREY);
      abDrawFlapsBar(x,y,val);
    }

    void abDrawFlaps(int x, int y, int val){
      static int bar;
      static int valOld;
      if(valOld != val){
        abDrawFlapsBar(x,y,val);
        valOld = val;
      }
    }
      
    void abDrawFlapsBar(int x, int y, int val){
        disp.fillRect(x+7,y+1,35,6,TFT_BLACK);
        int bar;
          switch(val){ // flaps display
            case 0:
              bar = 0;
            break;
            case 2: //1 for A320
              bar = 8;
            break;
            case 3:
              bar = 18;
            break;
            case 4:
              bar = 28;
            break;
            case 5:
              bar = 35;
            break;
            default:
              disp.drawRect(x+7,y+1,35,6,TFT_RED);
            break;
          }
        disp.fillRect(x+7,y+1,bar,6,TFT_WHITE);
    }

  //WARNING MSG

    void warnMsg(int x, int y, const char* msg, uint32_t colour){
      static int time;
      static int flash;
      static int flashOld;
      if(flashOld != flash){
        if(1 == flash){
          warnMsgDraw(x,y,msg,colour);
        } else {
          disp.fillRect(x,y,78,18,TFT_BLACK);
        }
        flashOld = flash;
      }
      if(_currentMillis - time >= 500){
        flash++;
        time = _currentMillis;
      }
      if(flash > 1){
        flash = 0;
      }
    }

    void warnMsgDraw(int x, int y, const char* msg, uint32_t colour){
      disp.fillRect(x,y,78,18,TFT_BLACK);
      disp.setTextColor(colour);disp.setFreeFont(FF17);disp.setTextDatum(1);
      disp.drawRect(x,y,78,18,colour);
      disp.drawString(msg,x+39,y+1);
    }

//RADIO

  void radioFreqDrawInit(int x, int y, const char* label, float ac, float sb){
    const char* labelOld = "";
    float acOld;
    float sbOld;
    radioFreqLabel(x,y,label,"VHF");
    radioFreqAc(x,y,ac,acOld);
    radioFreqSb(x,y,sb,sbOld);
  }

  void radioFreqDraw(int x, int y, const char* label, float ac, float sb){
    static float acOld;
    static float sbOld;
    static const char* labelOld = "VHF";
    if(labelOld != label){
      radioFreqLabel(x,y,label,labelOld);
      labelOld = label;
    }
    disp.setFreeFont(SS2); disp.setTextSize(1);
    if(acOld != ac){
      radioFreqAc(x,y,ac,acOld);
      acOld = ac;
    }
    if(sbOld != sb){
      radioFreqSb(x,y,sb,sbOld);
      sbOld = sb;
    }
  }

  void radioFreqLabel(int x, int y, const char* label, const char* labelOld){
    disp.setTextDatum(0);disp.setFreeFont(FF17);
    disp.setTextColor(TFT_BLACK);
    disp.drawString(labelOld,x+10,y-16);
    //disp.fillRect(x,y-16,30,16,TFT_BLACK);
    disp.setTextColor(TFT_ORANGE);
    disp.drawString(label,x+10,y-16);
  }

  void radioFreqAc(int x, int y, float ac, float acOld){
    disp.setFreeFont(SS2);disp.setTextDatum(0);
    disp.setTextColor(TFT_BLACK);
    disp.drawFloat(acOld,3,x,y);
    disp.setTextColor(TFT_ORANGE); 
    disp.drawFloat(ac,3,x,y);
  }

  void radioFreqSb(int x, int y, float sb, float sbOld){
    disp.setFreeFont(SS2);disp.setTextDatum(0);
    disp.setTextColor(TFT_BLACK);
    disp.drawFloat(sbOld,3,x,y+35);
    disp.setTextColor(TFT_ORANGE); 
    disp.drawFloat(sb,3,x,y+35);
  }

  radioFreqAb::radioFreqAb(int _x, int _y){
    x = _x;
    y = _y;
  }

  void radioFreqAb::init(float* _active, float* _standby, const char* _label){
    freqActive = _active;
    freqStandby = _standby;
    label = _label;
    draw(0);
    draw(1);
    drawLabel();
  }

  void radioFreqAb::run(){
    if(freqActiveOld != *freqActive){
      draw(0);
      freqActiveOld = *freqActive;
    }
    if(freqStandbyOld != *freqStandby){
      draw(1);
      freqStandbyOld = *freqStandby;
    }
    if(labelOld != label){
      drawLabel();
      labelOld = label;
    }
  }

  void radioFreqAb::draw(int freq){
    if(freq == 0){
      disp.setFreeFont(SS2);disp.setTextDatum(0);
      disp.setTextColor(TFT_BLACK);
      disp.drawFloat(freqActiveOld,3,x,y);
      disp.setTextColor(TFT_ORANGE); 
      disp.drawFloat(*freqActive,3,x,y);
    } else {
      disp.setFreeFont(SS2);disp.setTextDatum(0);
      disp.setTextColor(TFT_BLACK);
      disp.drawFloat(freqStandbyOld,3,x,y+35);
      disp.setTextColor(TFT_ORANGE); 
      disp.drawFloat(*freqStandby,3,x,y+35);
    }
  }

  void radioFreqAb::drawLabel(){
    disp.setTextDatum(0);disp.setFreeFont(FF17);
    disp.setTextColor(TFT_BLACK);
    disp.drawString(labelOld,x+10,y-16);
    disp.setTextColor(TFT_ORANGE);
    disp.drawString(label,x+10,y-16);
  }

  radioPanelControls::radioPanelControls(int x, int y, int *vhfSel, int **call, int **active, int **volume){
    this->x = x;
    this->y = y;
    this->vhfSel = vhfSel;
    this->call = call;
    this->active = active;
    this->volume = volume;
  }

  void radioPanelControls::init(){
    for(int i = 0; i < 2; i++){
      vhf1Call.init(180,40,"VHF1",call[0]);
      vhf2Call.init(225,40,"VHF2",call[1]);
      vhf3Call.init(272,40,"VHF3",call[2]);
      vhf1Vol.init(200,105,volume[0]);
      vhf2Vol.init(245,105,volume[1]);
      vhf3Vol.init(290,105,volume[2]);
      if(acType != AIRCRAFT_B787){
        drawActive(i);
      }
    }
  }

  void radioPanelControls::run(){
    vhf1Call.run();
    vhf2Call.run();
    vhf3Call.run();
    vhf1Vol.run();
    vhf2Vol.run();
    vhf3Vol.run();
    if(acType != AIRCRAFT_B787){
      indicatorGreen(200,80,active[0],&activeOld[0]);// VHF Volume on looping
      indicatorGreen(245,80,active[10],&activeOld[1]);
      indicatorGreen(290,80,active[2],&activeOld[2]);
    }
    if(vhfSelOld != *vhfSel){ //updating selection indicator bracket
      switch(*vhfSel){
        case 0:
          disp.drawRect(222,35,46,90,TFT_BLACK);
          disp.drawRect(269,35,46,90,TFT_BLACK);
          drawTouchBracket(177,35,46,90,10);
        break;
        case 1:
          disp.drawRect(177,35,46,90,TFT_BLACK);
          disp.drawRect(269,35,46,90,TFT_BLACK);
          drawTouchBracket(222,35,46,90,10);
        break;
        case 2:
          disp.drawRect(177,35,46,90,TFT_BLACK);
          disp.drawRect(222,35,46,90,TFT_BLACK);
          drawTouchBracket(269,35,46,90,10);
        break;
      }
      vhfSelOld = *vhfSel;
    }
  }

  void radioPanelControls::drawActive(int vhf){
    if(acType == AIRCRAFT_A320 || acType == AIRCRAFT_A330 || acType == AIRCRAFT_A350 || acType == AIRCRAFT_A380){
      switch(vhf){

      }
    }
    if(acType == AIRCRAFT_B747 || acType == AIRCRAFT_B777 || acType == AIRCRAFT_B787){

    }
  }

  welcomeMsg::welcomeMsg(){
  }

  void welcomeMsg::draw(){
    int rand = random(0,5);
    switch(rand){
      case 0:
        welcomeMsg1 = "If in doubt, go around :)";
        welcomeMsg2 = "It's also fun!";
      break;
      case 1:
        welcomeMsg1 = "Skip the radio check, controllers will love you for it";
        welcomeMsg2 = "Unless you use beyondATC, AI has no feelings (yet)";
      break;
      case 2:
        welcomeMsg1 = "May the winds be ever in your favour <3";
        welcomeMsg2 = "";
      break;
      case 3:
        welcomeMsg1 = "Why not fly somewhere new today? ";
        welcomeMsg2 = "Explore the world!";
      break;
      case 4:
        welcomeMsg1 = "Thank you for supporting OneBox!";
        welcomeMsg2 = "";
      break;
      case 5:
        welcomeMsg1 = "VATSIM is a great place to make friends!";
        welcomeMsg2 = "On the same NAT track? .msg!";
      break;
      default:
        welcomeMsg1 = "ERR";
        welcomeMsg2 = "ERR";
      break;
    }
    if(drawn == 1){
      disp.setFreeFont(A1);disp.setTextColor(TFT_GREEN);disp.setTextDatum(7);
      disp.drawString(welcomeMsg1,160,140);
      disp.drawString(welcomeMsg2,160,153);
      drawn = 0;
    }
  }

  void testDot(int x, int y, int colour){
    disp.fillCircle(x,y,2,colour);
    delay(100);
    disp.fillCircle(x,y,2,TFT_BLACK);
    delay(100);
  }