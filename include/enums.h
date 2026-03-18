#ifndef enums_h
#define enums_h

enum ROTARY_SIDE{
    ROTARY_LEFT = 1,
    ROTARY_RIGHT = 2
};

enum ROTARY_FUNC{
    ROTARY_INNER = 1,
    ROTARY_OUTER = 2,
    ROTARY_PRESS = 3,
    ROTARY_LONGPRESS = 4
};

enum CONTROL_MODES{
    MODE_SETTINGS = 0,
    MODE_AP = 1,
    MODE_EFIS = 2,
    MODE_COM = 3,
    MODE_LIGHTS = 4,
    MODE_PWR = 5
};

#endif