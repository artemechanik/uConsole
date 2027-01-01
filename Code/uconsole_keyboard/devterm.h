#ifndef DEVTERM_H
#define DEVTERM_H

#define KEY_LATENCY  1400
#include "state.h"

#include <USBComposite.h>

// HIDMouse with an extra AC Pan (horizontal wheel) byte at the end of the
// report. The stock HIDMouse report is buttons/X/Y/wheel only, so horizontal
// scrolling needs this class plus the matching descriptor field in
// uconsole_keyboard.ino. Button handling mirrors HIDMouse exactly.
class HIDMousePan : public HIDReporter {
  protected:
    uint8_t _buttons;
    uint8_t reportBuffer[6];
    void buttons(uint8_t b) {
      if (b != _buttons) {
        _buttons = b;
        move(0, 0, 0, 0);
      }
    }
  public:
    HIDMousePan(USBHID& HID, uint8_t reportID=HID_MOUSE_REPORT_ID)
      : HIDReporter(HID, hidReportMouse, reportBuffer, sizeof(reportBuffer), reportID), _buttons(0) {}
    void move(signed char x, signed char y, signed char wheel = 0, signed char pan = 0) {
      reportBuffer[1] = _buttons;
      reportBuffer[2] = x;
      reportBuffer[3] = y;
      reportBuffer[4] = wheel;
      reportBuffer[5] = pan;
      sendReport();
    }
    void click(uint8_t b = MOUSE_LEFT) {
      _buttons = b;
      move(0, 0, 0, 0);
      _buttons = 0;
      move(0, 0, 0, 0);
    }
    void press(uint8_t b = MOUSE_LEFT) { buttons(_buttons | b); }
    void release(uint8_t b = MOUSE_LEFT) { buttons(_buttons & ~b); }
    bool isPressed(uint8_t b = MOUSE_ALL) { return (b & _buttons) > 0; }
};

typedef struct key_debouncing{

  bool deing;//debouncing
  uint16_t de_time;
  
}KEY_DEB;

typedef struct keyboard_lock{
  
  uint16_t lock;//
  uint16_t time;//
  uint16_t begin;//
    
}KEYBOARD_LOCK;

typedef struct keyboard_state{

  uint8_t layer;
  uint8_t prev_layer;
  uint8_t fn_on;
  uint8_t select_on;
  uint16_t sf_on;//shift on
  
  uint8_t backlight;//0 1 2 3
  uint8_t lock;//0 1

  
  KEYBOARD_LOCK ctrl;
  KEYBOARD_LOCK shift;  
  KEYBOARD_LOCK alt;
  KEYBOARD_LOCK fn;
      
}KEYBOARD_STATE;

class DEVTERM {
  public:
    HIDKeyboard *Keyboard;
    HIDMousePan *Mouse;
    HIDJoystick *Joystick;
    HIDConsumer *Consumer;
    KEYBOARD_STATE Keyboard_state;
    USBCompositeSerial *_Serial;
    //if not to use USBCompositeSerial,then use default Serial
    //**Serial and USBCompositeSerial can not use together, otherwise the keyboard firmware uploading will be dead**
    //and you will need to find a way out to flash the stm32duino bootloader once again
    //USBSerial *_Serial;//_Serial = &Serial;
    State *state;
    uint32_t delta;
};

#define KEYBOARD_PULL 0 // 1 for PULLUP, 0 FOR PULLDOWN
#define KEYBOARD_LED_PWM_PERIOD 200

#endif
