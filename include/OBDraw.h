#ifndef OBDraw_h
#define OBDraw_h

//class OBDraw
//{
  //public:
    //OBDraw();
  #define COLOUR_GREY 0x2925

  void drawBegin();
  void drawLoop();
  void labelMDraw(int x, int y, const char* label, bool box, int colour);
  void knobInd(int a, int b, int x, int y);
    void knobPressInd(int a, int b, int x, int y);
    void switchRotaryInit(int x, int y, int *a, const char* label, bool box);
    void switchRotary(int x, int y, int *a, int *aOld, const char* label, bool box);
    void switchRotaryDraw(int x, int y, int *a);
    void switchRotaryLabel(int _x, int _y, const char* label, bool box);
    class switchRotary2{
      public:
        switchRotary2(int _x, int _y, int *_val, int *_a, const char **_label, bool _box);
        switchRotary2(int _x, int _y);
        switchRotary2(){
        };
        void init();
        void init(int *_val, int *_a, const char **_label, bool _box);
        void run();
        void draw();
        void drawLabel();
        void test(int x, int y, int z);
        void updateCoor(int _x, int _y);
      private:
        int x;
        int y;
        int *val;
        int valOld;
        int *a;
        int aOld;
        const char **label;
        bool box;
    };
    class switchRotary3L{
      public:
        switchRotary3L(int _x, int _y,int* _val,const char* _mainLabel,int* _vals,int* _angles,const char **_label, bool _box);
        switchRotary3L(){};
        void init();
        void init(int _x, int _y,int* _val,const char* _mainLabel,int* _vals,int* _angles,const char **_label, bool _box);
        void updateCoor(int x, int y);
        void run();
        void draw(int draw);
        void drawLabel();
        void drawMainLabel();
      private:
        int x;
        int y;
        int* val;
        int valOld;
        int* vals;
        int* angles;
        const char* mainLabel;
        const char **label;
        bool box;
    };
    class switchRotary3M{
      public:
        switchRotary3M(int _x, int _y,int* _val,const char* _mainLabel,int* _vals,int* _angles,const char **_label, bool _box);
        switchRotary3M(){};
        void init();
        void init(int _x, int _y,int* _val,const char* _mainLabel,int* _vals,int* _angles,const char **_label, bool _box);
        void updateCoor(int x, int y);
        void run();
        void draw(int draw);
        void drawLabel();
        void drawMainLabel();
      private:
        int x;
        int y;
        int* val;
        int valOld;
        int* vals;
        int* angles;
        const char* mainLabel;
        const char **label;
        bool box;
    };
    /*void switchRotaryInit2(int x, int y, int *_val, int *_a[], const char* label[], bool box);
    void switchRotary2(int x, int y, int *_val, int *_a[], const char* label[], bool box);
    void switchRotaryDraw2(int x, int y, int *a);
    void switchRotaryLabel2(int _x, int _y, const char* label, bool box);*/
    void switchRotarySInit(int x, int y, int *a);
    void switchRotaryS(int x, int y, int *a, int *_aOld);
    void switchRotarySDraw(int x, int y, int *a);
    void potInit(int _x, int _y, int *_a);
    void pot(int _x, int _y, int *_a, int *_aOld);
    void potDraw(int _x, int _y, int *_a);
    class knob{
      public:
        knob(int x,int y,int *angle);
        knob(){};
        void init();
        void init(int x,int y,int *angle);
        void run();
        void draw();
      private:
        int x,y,*angle,angleOld;
    };
    void drawTouchBracket(int a, int b, int c, int d,int e);
    void indicatorGreenInit(int x, int y, int val);
    void indicatorGreen(int x, int y, int *val, int *valOld);
    void modeSwiper(int mode, int page);
    void modeSwiperDraw(int mode);
    void pageSwiperDraw(int page);
    void modeSwiperClear();
  class modeSwipe{
    public:
      modeSwipe(int* mode);
      void run();
      void updatePageVar(int* pageVal);
      void updatePageActive(bool pageActive);
      void draw();
      void pageDraw();
      void clear();
      bool clearSwiper;
    private:
      int *mode;
      int modeOld;
      int *page;
      int pageOld;
      bool pageActive;
  };
  class abOhSwL{
    public: 
      abOhSwL(int _x, int _y, const char* _label, const char* _label2, const char* _msg, int _btnColour, int _msgType, bool _bracket);
      abOhSwL(int _x, int _y, int *_val,const char* _label, const char* _label2, int *_msgVal, const char* _msg, int _btnColour, int _msgType, bool _bracket);
      void init(int *_val, int *_msgVal);
      void init();
      void run();
      void drawBtn();
      void drawMsg();
    private:
      int x;
      int y;
      bool bracket;
      int *val;
      int *msgVal;
      const char* label;
      const char* label2;
      const char* msg;
      int valOld;
      int msgValOld;
      int btnColour;
      int msgType;
  };
  class abOhSwM{
    public: 
      abOhSwM(int _x, int _y, const char* _label, const char* _label2, const char* _msg, int _btnColour, int _msgType);
      void init(int *_val, int *_msgVal);
      void run();
      void draw();
    private:
      int x;
      int y;
      int *val;
      int *msgVal;
      const char* label;
      const char* label2;
      const char* msg;
      int valOld;
      int msgValOld;
      int btnColour;
      int msgType;
  };
  class abOhSwS{
    public: 
      abOhSwS(int _x, int _y, const char* _label, const char* _label2, int _btnColour, int _msgType);
      void init(int *_val, int *_msgVal);
      void run();
      void draw();
    private:
      int x;
      int y;
      int *val;
      int *msgVal;
      const char* label;
      const char* label2;
      int valOld;
      int msgValOld;
      int btnColour;
      int msgType;
  };
  class abPbS{ //airbus pushbutton small
    public:
      abPbS(int _x, int _y, const char* _label);
      abPbS(){};
      void init(int x, int y, const char* label, int *val);
      void init(int *_val);
      void run();
      void draw();
    private:
      int x;
      int y;
      const char* label;
      int *val;
      int valOld;
  };
  class abPbM{ //airbus pushbutton medium
    public:
      abPbM(int _x, int _y, const char* _label);
      void init(int *_val);
      void run();
      void draw();
    private:
      int x;
      int y;
      const char* label;
      int *val;
      int valOld;
  };
  class abPbL{ //airbus pushbutton large
    public:
      abPbL(int _x, int _y, const char* _label, bool _bracket);
      void init(int *_val);
      void run();
      void draw();
    private:
      int x;
      int y;
      const char* label;
      int *val;
      int valOld;
      bool bracket;
  };
  class bgMcp787PbM{
    public:
      bgMcp787PbM(int _x, int _y, int *_val, const char* _label);
      void init();
      void run();
      void draw();
    private:
      int x, y, valOld;
      int* val;
      const char* label;
  };
  class bgMcp777PbM{
    public:
      bgMcp777PbM(int _x, int _y, int *_val, const char* _label);
      void init();
      void run();
      void draw();
    private:
      int x, y, valOld;
      int* val;
      const char* label;
  };
  class bgOhPbM{
    public:
      bgOhPbM(int _x, int _y, int *_val, int *_warnVal, const char* label, const char** _labels, const char* _warnLabel, int warnType);
      void init();
      void run();
      void draw();
      void drawWarn();
      void drawLabel();
    private:
      int x, y, valOld, warnValOld, warn, warnType;
      int* val, *warnVal;
      const char* label;
      const char** labels, *warnLabel;
      bool safe = false;
  };
  void abEcamPbInit(int _x, int _y, const char* label, int *_a, const char* ni, const char* n,const char* i, const char* ii, const char* iii, const char* iv, const char* v, const char* vi, const char* vii, const char* viii, const char* ix, const char* x);
    void abEcamPb(int _x, int _y, int *_a, int *_aOld, const char* ni, const char* n, const char* i, const char* ii, const char* iii, const char* iv, const char* v, const char* vi, const char* vii, const char* viii, const char* ix, const char* x);
    void abEcamPbDraw(int _x, int _y, int *_a, const char* label);
  class abEcamPbA380{
    public:
      abEcamPbA380(int _x, int _y, const char* _label);
      void init(int *_val);
      void run(int *_val);
      void draw(int *_val);
    private:
      int x,y,valOld;
      const char* label;
      char* label2;
  };
  class abEfisPb2{
    public:
      abEfisPb2(int _x,int _y,const char* _label, int *_val);
      void init();
      void run();
    private:
      int x,y,valOld;
      const char* label;
      int *val;
      const char* labelName[6] = {"","CSTR","WPT","VORD","NDB","ARPT"};
      void draw();
  };
  void abEfisPbInit(int _x, int _y, const char* label, int *_a, const char* n,const char* i, const char* ii, const char* iii, const char* iv, const char* v);
    void abEfisPb(int _x, int _y, int *_a, int *_aOld, const char* n, const char* i, const char* ii, const char* iii, const char* iv, const char* v);
    void abEfisPbDraw(int _x, int _y, int *_a, const char* label);
  void rndBtnLAInit(int x, int y, bool bracket, int _a, const char* _label1, const char* _label2);
    void rndBtnLADraw(int x, int y, int a, const char* label, const char* label2);
    void rndBtnLA(int x, int y, int a, int _aOld, const char* label, const char* label2);
  class rndBtnL{ //round button mode-change, large
    public:
      rndBtnL(int x,int y,int *val,const char* label,bool bracket);
      void init();
      void run();
      void draw();
    private:
      int x,y,*val,valOld;
      bool bracket;
      const char* label;
  };
  class rndBtnLM{ //round button mode-change, large
    public:
      rndBtnLM(int x,int y,int *val,const char** label,int *colours,bool bracket);
      void init();
      void run();
      void draw();
    private:
      int x,y,*val,valOld,*colours;
      bool bracket;
      const char** label;
  };
  class rndBtnM{ //round button mode-change, large
    public:
      rndBtnM(int x,int y,int *val,const char* label);
      void init();
      void run();
      void draw();
    private:
      int x,y,*val,valOld;
      const char* label;
  };
  class rndBtnMM{ //round button mode-change, large
    public:
      rndBtnMM(int x,int y,int *val,const char** label,int *colours);
      void init();
      void run();
      void draw();
    private:
      int x,y,*val,valOld,*colours;
      const char** label;
  };
  void rndBtnLTInit(int _x, int _y, const char* _label, int _a, bool _bracket);
    void rndBtnLT(int _x, int _y, int _a, int _aOld);
    void rndBtnLTDraw(int x, int y, int a);
  void rndMBtnL(int x, int y, const char* label);
    void rndMBtnL(int x, int y, bool pressed);
  
  class rndMBtnS{
    public:
      rndMBtnS(int _x, int _y, const char* _label);
      void init(bool _pressed);
      void run(bool _pressed);
      void draw(bool _pressed);
    private:
      int x;
      int y;
      int pressed;
      int pressedOld;
      const char* label;
  };
  void callBtnM(int x, int y);
    void callBtnM(int x, int y, bool pressed, int timer);
  void abFcuHdgInit(int x, int y, int *val, int *label, int *mgd);
    void abFcuHdg(int x, int y, int *val, int *label, int *mgd);
    void abFcuHdgVal(int x, int y, int val, int valOld);
    void abFcuHdgLabel(int x, int y, int label);
    void abFcuHdgMgd(int x, int y, int mgd);
  class abFcuSpdA380{
    public: 
      abFcuSpdA380(int _x, int _y);
      void init (float *_hdg,int *_vsFpa);
      void run();
      void drawLabel();
      void drawSpdVal();
      void testSpd(int interval, bool mach);
    private:
      int x;
      int y;
      float *spd;
      float spdOld;
      int *spdMach;
      int spdMachOld;
  };
  class abFcuHdgA380{
    public: 
      abFcuHdgA380(int _x, int _y);
      void init (int *_hdg,int *_vsFpa);
      void run();
      void drawLabel();
      void drawHdgVal();
    private:
      int x;
      int y;
      int *hdg;
      int hdgOld;
      int *vsFpa;
      int vsFpaOld;
  };
  class abFcuAltA380{
    public: 
      abFcuAltA380(int _x, int _y);
      void init(int *_alt, int *_inc);
      void run();
      void drawInc();
      void drawAltVal();
    private:
      int x;
      int y;
      int *alt;
      int altOld;
      int *inc;
      int incOld;
  };
  class abFcuVsA380{
    public: 
      abFcuVsA380(int _x, int _y);
      void init(int *_vs, int *_mgd, int *_fpaOn, float *_fpa);
      void run();
      void drawLabel();
      void drawVs();
    private:
      int x;
      int y;
      int *vs;
      int vsOld;
      int *mgd;
      int mgdOld;
      int *fpaOn;
      int fpaOnOld;
      float *fpa;
      float fpaOld;
  };
  
  class bgMcpSpd{
    public:
      bgMcpSpd(int _x, int _y, float *_spdMach, int *_unit, int *_mgd);
      void init();
      void run();
      void drawVal();
      void drawLabel();
    private:
      int x, y, unitOld, mgdOld;
      int *unit, *mgd;
      float *spdMach;
      float spdMachOld;
  };
  class bgMcpHdg{
    public:
      bgMcpHdg(int _x, int _y, int *_hdg, int *_trk);
      void init();
      void run();
      void drawVal();
      void drawLabel();
    private:
      int x,y,*hdg,*trk,hdgOld,trkOld;
  };
  class bgMcpAlt{
    public: 
      bgMcpAlt(int _x, int _y, int *_alt, int *_inc);
      void init();
      void run();
      void drawInc();
      void drawAltVal();
    private:
      int x;
      int y;
      int *alt;
      int altOld;
      int *inc;
      int incOld;
  };
  class bgMcpVs{
    public: 
      bgMcpVs(int _x, int _y, int *_vs, int *_mgd, int *_fpaOn, float *_fpa);
      void init();
      void run();
      void drawLabel();
      void drawVs();
    private:
      int x,y,*vs,vsOld,*mgd,mgdOld,*fpaOn,fpaOnOld;
      float *fpa,fpaOld;
  };
  class abFmaModes{
    public:
      abFmaModes(int _x, int _y);
      void init(int *_latMode, int *_latModeArmed, int *_vertMode, int*_vertModeArmed, int *_vs, int *_fmaCruiseAltMode, int *_spdMode, int *_spdMach, int *_spdMsg, int *_flexTemp, int *_abVal, int *_exped);
      void run();
      void drawLatMode();
      void drawLatVert(int drawMode);
      void drawBox(int drawMode,bool draw);
      void updateVertMode(bool second);
      void updateLatMode(bool second);
      void loopVertMode();
      void loopLatMode();
      void loopSpdMode();
      void testVertMode(int interval, int interval2);
      void updateSpdMode();
      bool vertBoxActive;
      bool latBoxActive;
      bool spdBoxActive;
      bool vertBoxDraw;
      bool vertBoxDrawOld;
      bool latBoxDraw;
      bool latBoxDrawOld;
      bool spdBoxDraw;
      bool spdBoxDrawOld;
      bool combDispActive;
    private:
      int x;
      int y;
      int latTimer;
      int vertTimer;
      int spdTimer;
      int latTimerFlip;
      int vertTimerFlip;
      int spdTimerFlip;
      bool spdSecondActive;
      bool vertSecondActive;
      bool latSecondActive;
      bool spdDispSecond;
      bool vertDispSecond;
      bool latDispSecond;
      String latMain;
      String vertMain;
      String spdMain;
      String latSecond;
      String vertSecond;
      String spdSecond;
      String spdDisp;
      String spdDispOld;
      String latDisp;
      String latDispOld;
      String vertDisp;
      String vertDispOld;
      String *combDisp;
      String flexPos;
      String flexTempPrint;
      int *latMode;
      int latModeOld;
      int *latModeArmed;
      int latModeArmedOld;
      int *vertMode;
      int vertModeOld;
      int *vertModeArmed;
      int vertModeArmedOld;
      int *spdMode;
      int spdModeOld;
      int *spdMsg;
      int spdMsgOld;
      int *spdMach;
      int *abVal;
      int abValOld;
      int *flexTemp;
      int *vs;
      int *fmaCruiseAltMode;
      int *exped;
  };
  class efisBaroA380{
    public:
      efisBaroA380(int _x, int _y);
      void init(int* _std, int* _unit, float* _standby, int* _qnhHpa, float* _qnhHg);
      void init(int* _std, int* _unit, int* _qnhHpa, float* _qnhHg);
      void run();
      void drawLabel();
      void drawVal();
      void drawStandby();
      void drawUnit();
    private:
      int x = 0;
      int y = 0;
      int type = 0;
      int* std;
      int stdOld = 1;
      int* unit;
      int unitOld = 0;
      float* standby;
      float standbyOld = 0;
      int* qnhHpa;
      int qnhHpaOld = 1013;
      float* qnhHg;
      float qnhHgOld = 29.92;
  };
  void abFcuSpdInit(int x, int y, float *val, int *label, int *_mgd);
    void abFcuSpd(int x, int y, float *val, int *label, int *_mgd);
    void abFcuSpdLabel(int x, int y, int label, int labelOld);
    void abFcuSpdVal(int x, int y, float val, float valOld, int label, int labelOld);
  void abFcuAltInit(int x, int y, int *_val, int *_inc, int *_mgd);
    void abFcuAlt(int x, int y, int *val, int *inc, int *mgd);
    void abFcuAltVal(int x, int y, int val, int valOld);
    void abFcuAltInc(int x, int y, int inc);
    void abFcuAltMgd(int x, int y, int mgd);
  void abFcuVsInit(int x, int y, int *val, int *label, int *managed);
    void abFcuVs(int x, int y, int *val, int *label, int *managed);
    void abFcuVsLabel(int x, int y, int label);
    void abFcuVsVal(int x, int y, int val, int valOld, int label, int labelOld);
  //void zuluTime(int x, int y, bool clear);
    void drawZuluTime(int x, int y, String *time, String *timeOld, int *timeMillis);
  void spoilersDrawInit(int x, int y, bool arm, float val, int left, int right);
    void spoilersDraw(int x, int y, bool arm, float val, int left, int right);
    int drawValCalc(float x);
  void abAutobrakeInit(int x, int y, int val, int decel);
    void abAutobrake(int x, int y, int val, int decel);
    void abAutobrakeDraw(int x, int y, int val, int decel);
  void abDrawFlapsInit(int x, int y, int val);
    void abDrawFlaps(int x, int y, int val);
    void abDrawFlapsBar(int x, int y, int val);
  void warnMsg(int x, int y, const char* msg, uint32_t colour);
    void warnMsgDraw(int x, int y, const char* msg, uint32_t colour);
  void radioFreqDrawInit(int x, int y, const char* label, float ac, float sb);
    void radioFreqDraw(int x, int y, const char* label, float ac, float sb);
    void radioFreqLabel(int x, int y, const char* label, const char* labelOld);
    void radioFreqAc(int x, int y, float ac, float acOld);
    void radioFreqSb(int x, int y, float sb, float sbOld);
  class radioFreqAb{
    public:
      radioFreqAb(int _x, int _y);
      void init(float* _active, float* _standby, const char* _label);
      void run();
      void draw(int freq);
      void drawLabel();
    private:
      int x;
      int y;
      const char* label;
      const char* labelOld = "";
      float* freqActive;
      float freqActiveOld;
      float* freqStandby;
      float freqStandbyOld;
  };
  class radioPanelControls{
      abPbS vhf1Call;
      abPbS vhf2Call;
      abPbS vhf3Call;
      knob vhf1Vol;
      knob vhf2Vol;
      knob vhf3Vol;
    public:
      radioPanelControls(int x, int y, int *vhfSel, int **call, int **active, int **volume);
      void init();
      void run();
      void drawCall(int vhf);
      void drawVolume(int vhf);
      void drawActive(int vhf);
    private:
      int x,y,*vhfSel,vhfSelOld,**call,*callOld,**active,*activeOld,**volume,*volumeOld;
  };
  class rSwM{
  public:
    rSwM(int _x, int _y, const char* _label, const char* _opt1, const char* _opt2, bool _bracket);
    rSwM(int _x, int _y, const char* _label, const char* _opt1, const char* _opt2, const char* _opt3, bool _bracket);
    void init(int *_val);
    void run();
    void draw();
  private:
    int x;
    int y;
    const char* label;
    const char* opt1;
    const char* opt2;
    const char* opt3 = "";
    bool bracket;
    int *val;
    int valOld;
    int options;
  };
  class rSwDM{
    public:
      rSwDM(int _x, int _y, const char* _label, const char* _opt1, const char* _opt2, bool _bracket);
      rSwDM(int _x, int _y, const char* _label, const char* _opt1, const char* _opt2, const char* _opt3, bool _bracket);
      void init(int *_val1, int *_val2);
      void run();
      void draw();
    private:
      int x;
      int y;
      int *val1;
      int *val2;
      const char* label;
      const char* opt1;
      const char* opt2;
      const char* opt3 = "";
      bool bracket;
      int valOld;
      int val2Old;
      int options;
  };
  class rSwMW{
    public:
      rSwMW(int _x, int _y, int _options, int *_val, int *_val2, int *_values, const char *_label, const char **_label2, int *colours, int *colour2, bool _bracket);
      rSwMW(int _x, int _y, int _options, int *_val, int *_values, const char *_label, const char **_label2, int *_colours, bool _bracket);
      rSwMW();
      void init();
      void initSeparate(int _x, int _y, int _options, int *_val, int *_val2, int *_values, const char *_label, const char **_label2, int *_colours, int *_colours2, bool _bracket);
      void run();
      void draw();
    private:
      int x,y,options,*val,valOld,*val2,val2Old,*values,*colours,*colours2;
      const char *label, **label2;
      bool bracket,val2Active;
  };
  class rSwMN{
    public:
      rSwMN(int _x, int _y, int _options, int *_val, int *_val2, int *_values, const char *_label, const char **_label2, int *colours, int *colour2);
      rSwMN(int _x, int _y, int _options, int *_val, int *_values, const char *_label, const char **_label2, int *colours);
      rSwMN();
      void init();
      void initSeparate(int _x, int _y, int _options, int *_val, int *_val2, int *_values, const char *_label, const char **_label2, int *_colours, int *_colours2);
      void run();
      void draw();
    private:
      int x,y,options,*val,valOld,*val2,val2Old,*values,*colours,*colours2;
      const char *label, **label2;
      bool val2Active;
  };
  class abEngIgnit{
      switchRotary2 engIgnitRot;
      switchRotary3L engIgnitRot2;
    public:
      abEngIgnit(int _x, int _y,int *_ignit, int **_eng, int **_rng);
      void initD(); 
      //non updating void initD(int *_ignit, int _eng[4], int *_rng); //red boot loop (int *_ignit, int *_eng[4], int *_rng); (2)(int *_ignit, int _eng[4], int *_rng); 
      void runD();
      void drawD(int draw);
      void initQ();
      void runQ();
      void drawQ(int draw);
    private:
      int x;
      int y;
      int *ignit;
      int ignitOld;
      int **eng; //non updating int *eng; same as red boot loop
      int eng1;
      int eng2;
      int engOld[4];
      int **rng;
      int rngOld[4];
      int engValues[2] = {0,1};
      const char *valveLabels[3] = {"On","Off",""};
      const char *nullLabels[4] = {"","","",""};
      int colours[4] = {COLOUR_GREY,TFT_WHITE,TFT_WHITE,TFT_BLACK};
      int rngColour[4] = {COLOUR_GREY,TFT_WHITE,TFT_GREEN,TFT_BLACK};
      int swAngles[3] = {315,0,45};
      const char *swLabel[3] = {"CRNK","NORM","IGNIT"};
      const char *engNum[4] = {"1","2","3","4"};
      rSwMW dualEng1{};
      rSwMW dualEng2{};
      rSwMN quadEng1{};
      rSwMN quadEng2{};
      rSwMN quadEng3{};
      rSwMN quadEng4{};
  };
  void rSwMWInit(int x, int y, const char **label, const char **label2, bool bracket);
    void rSwMWDraw(int x, int y, const char **label, int *value, int *values, int *colours);
  void rSwMNInit(int x, int y, const char **label, const char **label2);
    void rSwMNDraw(int x, int y, const char **label, int *value, int *values, int *colours);
  class welcomeMsg{
    public:
      welcomeMsg();
      void draw();
      bool drawn = 1;
    private:
      String welcomeMsg1;
      String welcomeMsg2;
  };
  void testDot(int x, int y, int colour);
  //private:
  
//};

#endif
