#include "ir_controller.h"

IRController::IRController(const Mode *modesArray, int numModesArray)
    : currentState(OFF),
      currentModeIndex(0),
      lastCommandTime(0),
      powerButtonHoldStart(0),
      powerToggleExecuted(false),
      brightness(8),
      scrollSpeed(80),
      modes(modesArray),
      numModes(numModesArray),
      onStateChange(nullptr),
      onModeChange(nullptr),
      onBrightnessChange(nullptr),
      onSpeedChange(nullptr) {}

void IRController::setCallbacks(void (*stateCallback)(State), void (*modeCallback)(int, String), void (*brightnessCallback)(byte), void (*speedCallback)(int))
{
  onStateChange = stateCallback;
  onModeChange = modeCallback;
  onBrightnessChange = brightnessCallback;
  onSpeedChange = speedCallback;
}

void IRController::handleCommand(uint16_t command)
{
  unsigned long now = millis();

  if (command == CMD_POWER_BUTTON)
  {
    if (powerButtonHoldStart == 0)
    {
      powerButtonHoldStart = now;
      powerToggleExecuted = false;
      Serial.println("Power button pressed. Starting hold timer...");
    }

    if (now - powerButtonHoldStart >= HOLD_TIME_MS + COOLDOWN_TIME)
    {
      powerButtonHoldStart = 0;
    }

    if (!powerToggleExecuted &&
        (now - powerButtonHoldStart >= HOLD_TIME_MS) &&
        (now - powerButtonHoldStart <= HOLD_TIME_MS + COOLDOWN_TIME))
    {
      handlePowerToggle();
      powerToggleExecuted = true;
      lastCommandTime = now;
    }
  }
  else if (command == CMD_VOL_UP)
  {
    increaseBrightness();
    lastCommandTime = now;
  }
  else if (command == CMD_VOL_DOWN)
  {
    decreaseBrightness();
    lastCommandTime = now;
  }
  else if (command == CMD_UP)
  {
    increaseSpeed();
    lastCommandTime = now;
  }
  else if (command == CMD_DOWN)
  {
    decreaseSpeed();
    lastCommandTime = now;
  }
  else
  {
    powerButtonHoldStart = 0;

    if (now - lastCommandTime < COOLDOWN_TIME)
    {
      return;
    }

    if (currentState != OFF)
    {
      if (command == CMD_PREV_TRACK)
      {
        transitionToPrevState();
        lastCommandTime = now;
      }
      else if (command == CMD_NEXT_TRACK)
      {
        transitionToNextState();
        lastCommandTime = now;
      }
    }

    handleModeCommand(command);
    lastCommandTime = now;
  }
}

void IRController::transitionToNextState()
{
  currentModeIndex = (currentModeIndex + 1) % numModes;
  if (currentState == OFF)
  {
    currentState = ACTIVE;
  }
  if (onModeChange)
  {
    onModeChange(currentModeIndex, modes[currentModeIndex].message);
  }
  if (onStateChange)
  {
    onStateChange(currentState);
  }
  Serial.print("Next mode: ");
  Serial.println(modes[currentModeIndex].message);
}

void IRController::transitionToPrevState()
{
  currentModeIndex = (currentModeIndex - 1 + numModes) % numModes;
  if (currentState == OFF)
  {
    currentState = ACTIVE;
  }
  if (onModeChange)
  {
    onModeChange(currentModeIndex, modes[currentModeIndex].message);
  }
  if (onStateChange)
  {
    onStateChange(currentState);
  }
  Serial.print("Previous mode: ");
  Serial.println(modes[currentModeIndex].message);
}

void IRController::handlePowerToggle()
{
  if (currentState != OFF)
  {
    currentState = OFF;
  }
  else
  {
    currentState = ACTIVE;
  }
  if (onStateChange)
  {
    onStateChange(currentState);
  }
  Serial.print("Power toggle. New state: ");
  Serial.println(currentState == OFF ? "OFF" : "ACTIVE");
}

void IRController::handleModeCommand(uint16_t command)
{
  for (int i = 0; i < numModes; i++)
  {
    if (modes[i].command == command)
    {
      currentModeIndex = i;
      if (currentState == OFF)
      {
        currentState = ACTIVE;
      }
      if (onModeChange)
      {
        onModeChange(currentModeIndex, modes[currentModeIndex].message);
      }
      if (onStateChange)
      {
        onStateChange(currentState);
      }
      Serial.print("Mode changed to: ");
      Serial.println(modes[currentModeIndex].message);
      return;
    }
  }
}

void IRController::increaseBrightness()
{
  if (brightness < 12)
  {
    brightness++;
    Serial.print("Brightness increased to: ");
    Serial.println(brightness);
    if (onBrightnessChange)
    {
      onBrightnessChange(brightness);
    }
  }
}

void IRController::decreaseBrightness()
{
  if (brightness > 2)
  {
    brightness--;
    Serial.print("Brightness decreased to: ");
    Serial.println(brightness);
    if (onBrightnessChange)
    {
      onBrightnessChange(brightness);
    }
  }
}

void IRController::increaseSpeed()
{
  if (scrollSpeed > 20)
  {
    scrollSpeed -= 10;
    Serial.print("Scroll speed increased (delay: ");
    Serial.print(scrollSpeed);
    Serial.println("ms)");
    if (onSpeedChange)
    {
      onSpeedChange(scrollSpeed);
    }
  }
}

void IRController::decreaseSpeed()
{
  if (scrollSpeed < 200)
  {
    scrollSpeed += 10;
    Serial.print("Scroll speed decreased (delay: ");
    Serial.print(scrollSpeed);
    Serial.println("ms)");
    if (onSpeedChange)
    {
      onSpeedChange(scrollSpeed);
    }
  }
}