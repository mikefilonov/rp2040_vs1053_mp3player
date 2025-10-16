#ifndef NAVIGATION_H
#define NAVIGATION_H

#include <Adafruit_seesaw.h>

#define SS_SWITCH_SELECT 1
#define SS_SWITCH_UP 2
#define SS_SWITCH_LEFT 3
#define SS_SWITCH_DOWN 4
#define SS_SWITCH_RIGHT 5

#define SEESAW_ADDR 0x49


class NavigationWheelController {
    public:
      virtual void onSelectButtonPress() = 0;
      virtual void onUpButtonPress() = 0;
      virtual void onDownButtonPress() = 0;
      virtual void onLeftButtonPress() = 0;
      virtual void onRightButtonPress() = 0;
      virtual void onWheelSpin(int8_t delta) = 0;
};


void navigationSetup();
void navigationLoop(NavigationWheelController*);

#endif
