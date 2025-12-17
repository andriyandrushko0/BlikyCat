#ifndef IR_CONTROLLER_H
#define IR_CONTROLLER_H

#include <Arduino.h>

// IR Command Codes
#define CMD_POWER_BUTTON 0x0
#define CMD_VOL_UP 0x1
#define CMD_VOL_DOWN 0x9
#define CMD_FUNC 0x2
#define CMD_PREV_TRACK 0x4
#define CMD_PAUSE 0x5
#define CMD_NEXT_TRACK 0x6
#define CMD_DOWN 0x8
#define CMD_UP 0xA
#define CMD_0 0xC
#define CMD_1 0x10
#define CMD_2 0x11
#define CMD_3 0x12
#define CMD_4 0x14
#define CMD_5 0x15
#define CMD_6 0x16
#define CMD_7 0x18
#define CMD_8 0x19
#define CMD_9 0x1A

// Mode structure
struct Mode
{
  uint16_t command;
  String message;
};

// Timing constants
const unsigned long COOLDOWN_TIME = 250;
const unsigned long HOLD_TIME_MS = 750;

// State enum
enum State
{
  OFF,
  ACTIVE,
  NUM_STATES
};

// IR Controller class
class IRController
{
private:
  State currentState;
  int currentModeIndex;
  unsigned long lastCommandTime;
  unsigned long powerButtonHoldStart;
  bool powerToggleExecuted;
  byte brightness;
  int scrollSpeed;

  const Mode *modes;
  int numModes;

  // Callbacks
  void (*onStateChange)(State);
  void (*onModeChange)(int, String);
  void (*onBrightnessChange)(byte);
  void (*onSpeedChange)(int);

public:
  IRController(const Mode *modesArray, int numModesArray);

  void setCallbacks(void (*stateCallback)(State), void (*modeCallback)(int, String), void (*brightnessCallback)(byte) = nullptr, void (*speedCallback)(int) = nullptr);

  void handleCommand(uint16_t command);

  State getCurrentState() const { return currentState; }
  int getCurrentModeIndex() const { return currentModeIndex; }
  String getCurrentMessage() const { return modes[currentModeIndex].message; }
  byte getBrightness() const { return brightness; }
  int getScrollSpeed() const { return scrollSpeed; }

private:
  void transitionToNextState();
  void transitionToPrevState();
  void handlePowerToggle();
  void handleModeCommand(uint16_t command);
  void increaseBrightness();
  void decreaseBrightness();
  void increaseSpeed();
  void decreaseSpeed();
};

#endif