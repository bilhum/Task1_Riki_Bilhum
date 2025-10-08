#ifndef LED_H
#define LED_H

#include <Arduino.h>

class Led {
  private:
    int pin;
  public:
    Led(int pin);
    void begin();
    void on();
    void off();
};

#endif
