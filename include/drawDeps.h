#ifndef drawDeps_h
#define drawDeps_h

#include <TFT_eSPI.h>
#include "Free_Fonts.h"
#include "obDraw.h"

#define GFXFF 1

#define COLOUR_GREY 0x2925 
#define BUTTON_GREY 0x0841
#define OL_GREY 0xBDD7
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

#endif