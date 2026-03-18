#ifndef drawDeps_h
#define drawDeps_h

#include <TFT_eSPI.h>
#include "Free_Fonts.h"
#include "obDraw.h"

#define GFXFF 1

//RGB565 FORMAT, FIND COLOUR PICKER ONLINE
#define COLOUR_GREY 0x2925 
#define BUTTON_GREY 0x0841
#define OL_GREY 0xBDD7
#define BG_777GREEN 0x0640
#define BG_777BROWN 0x20e2
#define BG_747ORANGE 0xd4c3

extern int values012[];
extern int values01[];

#include "Font5x7FixedMono.h"
#define A1 &Font5x7FixedMono
#include "SevenSegmentRegular_28Nov2420pt7b.h"
#define SS1 &SevenSegmentRegular_28Nov2420pt7b
#include "SevenSegmentRegular_9Jun2520pt7b.h"
#define SS2 &SevenSegmentRegular_9Jun2520pt7b
#include "B612_Regular10pt7b.h"
#define B612a &B612_Regular10pt7b

extern TFT_eSPI disp;
extern TFT_eSprite switchSprite;
extern TFT_eSprite switchSprite2;
extern TFT_eSprite rotarySprite;
extern TFT_eSprite rotarySpriteS;
extern TFT_eSprite rotarySpriteL;
extern TFT_eSprite rotarySpriteM;

extern int boeingBtnColour;
extern int boeingLtColour;
extern int boeingAcntColour;
extern int boeingOffColour;
extern int obButtonColour;
extern int obLightColour;
extern int obAccentColour;
extern int obOffColour;
extern int acType;

#define acA32NX 0
#define acA330X 1
#define acA380X 2
#define acA350 3
#define ac787 4
#define ac777 5
#define ac747 6

#endif