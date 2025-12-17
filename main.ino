/**
 * LED Matrix Display Controller with IR Remote
 *
 * Features:
 * - 96x16 LED Matrix display (12x2 modules)
 * - Cyrillic and English text support
 * - IR remote control
 * - RGB LED status indicator
 * - Buzzer feedback
 * - Adjustable brightness and scroll speed
 */

#include <IRremote.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Max72xxPanel.h>
#include "bitmap_font.h"
#include "ir_controller.h"

// ============================================================================
// PIN DEFINITIONS
// ============================================================================

const int LED_RED = 4;
const int LED_GREEN = 5;
const int LED_BLUE = 6;
const int BUZZER_PIN = 3;
const int IR_RECEIVE_PIN = 2;
const int pinCS = 53;

// ============================================================================
// HARDWARE CONFIGURATION
// ============================================================================

const int numberOfHorizontalDisplays = 12;
const int numberOfVerticalDisplays = 2;
const int MAX_LED_BRIGHTNESS = 80;

Max72xxPanel matrix = Max72xxPanel(pinCS, numberOfHorizontalDisplays, numberOfVerticalDisplays);

// ============================================================================
// SCROLL SPEED CONTROL
// ============================================================================

const int minScrollSpeed = 60;
const int maxScrollSpeed = 15;
int scrollDelay = 40;

void onSpeedChange(int newSpeed)
{
  if (newSpeed <= minScrollSpeed && newSpeed >= maxScrollSpeed)
  {
    scrollDelay = newSpeed;
    Serial.print("Scroll speed changed to: ");
    Serial.println(scrollDelay);
  }
}

// ============================================================================
// DISPLAY DRAWING
// ============================================================================

void drawPixel(int x, int y)
{
  if (x >= 0 && x < matrix.width() && y >= 0 && y < matrix.height())
  {
    matrix.drawPixel(x, y, HIGH);
  }
}

// ============================================================================
// MODE DEFINITIONS
// ============================================================================

const Mode modes[] = {
    {CMD_0, "ПОСМІХНИСЬ, ЧИ ШО"},
    {CMD_1, "Send nudes!"},
    {CMD_2, "ВІТЕР В ХАРЮ, Я Х**РЮ"},
    {CMD_3, "FREE AZOV"},
    {CMD_4, "А ТИ ПРАСКУ ВИМКНУВ?"},
    {CMD_5, "Mode 5"},
    {CMD_6, "Mode 6"},
    {CMD_7, "Mode 7"},
    {CMD_8, "ХО-ХО-ХО СУЧЕНЬКИ"},
    {CMD_9, "ТИЩЕНКО ПІДАР"}};

const int NUM_MODES = sizeof(modes) / sizeof(modes[0]);
IRController irController(modes, NUM_MODES);

// ============================================================================
// RGB LED CONTROL
// ============================================================================

void setRGBColor(int red, int green, int blue)
{
  analogWrite(LED_RED, red ? MAX_LED_BRIGHTNESS : 0);
  analogWrite(LED_GREEN, green ? MAX_LED_BRIGHTNESS : 0);
  analogWrite(LED_BLUE, blue ? MAX_LED_BRIGHTNESS : 0);
}

// ============================================================================
// BUZZER CONTROL
// ============================================================================

unsigned long lastBeepTime = 0;
int remainingBeeps = 0;
int beepDuration = 100;
const int beepGap = 150;

void beepBuzzer(int numBeeps = 1, int duration = 100)
{
  remainingBeeps = numBeeps;
  beepDuration = duration;
  lastBeepTime = millis();
}

void updateBuzzer()
{
  if (remainingBeeps == 0)
    return;

  unsigned long now = millis();

  if (now - lastBeepTime > (beepDuration + beepGap))
  {
    digitalWrite(BUZZER_PIN, HIGH);
    delayMicroseconds(beepDuration * 1000);
    digitalWrite(BUZZER_PIN, LOW);
    remainingBeeps--;
    lastBeepTime = now;
  }
}

// ============================================================================
// BRIGHTNESS CONTROL
// ============================================================================

void onBrightnessChange(byte newBrightness)
{
  matrix.setIntensity(newBrightness);
  Serial.print("Display brightness set to: ");
  Serial.println(newBrightness);
}

// ============================================================================
// TEXT SCROLLING (Variable Declarations)
// ============================================================================

String currentMessage = "";
int scrollX = 96;
unsigned long lastScrollTime = 0;
bool isScrolling = false;
int displayWidth = 0;
int textWidth = 0;
unsigned long buzzerEndTime = 0;

// ============================================================================
// STATE MANAGEMENT
// ============================================================================

void onStateChange(State newState)
{
  if (newState == OFF)
  {
    Serial.println("State: OFF (Display disabled)");
    setRGBColor(1, 0, 0); // Red LED
    beepBuzzer(1, 100);
    isScrolling = false;
    matrix.fillScreen(LOW);
    matrix.write();
  }
  else
  {
    Serial.println("State: ACTIVE (Display enabled)");
    setRGBColor(0, 0, 1); // Blue LED
    beepBuzzer(2, 150);
    startScrolling(irController.getCurrentMessage());
  }
}

// ============================================================================
// TEXT SCROLLING
// ============================================================================

void onModeChange(int modeIndex, String message)
{
  Serial.print("Mode changed to: ");
  Serial.println(message);
  startScrolling(message);
}

void startScrolling(String message)
{
  currentMessage = message;
  displayWidth = numberOfHorizontalDisplays * 8;
  textWidth = getStringWidth(message.c_str());
  scrollX = displayWidth;
  lastScrollTime = millis();
  isScrolling = true;
}

void updateScroll()
{
  if (!isScrolling)
  {
    return;
  }

  unsigned long now = millis();

  if (now - lastScrollTime >= scrollDelay)
  {
    matrix.fillScreen(LOW);
    drawString(scrollX, 0, currentMessage.c_str());
    matrix.write();

    scrollX--;
    lastScrollTime = now;

    if (scrollX < -textWidth)
    {
      scrollX = displayWidth;
    }
  }
}

// ============================================================================
// SETUP
// ============================================================================

void setup()
{
  Serial.begin(9600);
  delay(100);

  // Initialize RGB LED pins
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);

  // Initialize buzzer pin
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Initialize IR receiver
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);

  // Initialize matrix display
  matrix.setIntensity(6);
  matrix.setTextWrap(false);

  // Configure rotation for each module
  for (int i = 0; i < numberOfHorizontalDisplays * numberOfVerticalDisplays; i++)
  {
    if (i < numberOfHorizontalDisplays)
    {
      matrix.setRotation(i, 1);
    }
    else
    {
      matrix.setRotation(i, 3);
    }
  }

  // Set position mapping for 2-row layout
  for (int y = 0; y < numberOfVerticalDisplays; y++)
  {
    for (int x = 0; x < numberOfHorizontalDisplays; x++)
    {
      int dev = y * numberOfHorizontalDisplays + x;
      int px = (y == 1) ? (numberOfHorizontalDisplays - 1 - x) : x;
      matrix.setPosition(dev, px, y);
    }
  }

  // Initialize graphics display and IR callbacks
  setGraphicsDisplay(&matrix);
  irController.setCallbacks(onStateChange, onModeChange, onBrightnessChange, onSpeedChange);

  // Start in OFF state
  matrix.fillScreen(LOW);
  matrix.write();
  onStateChange(OFF);
}

// ============================================================================
// MAIN LOOP
// ============================================================================

void loop()
{
  // Handle IR remote commands
  if (IrReceiver.decode())
  {
    uint16_t receivedCommand = IrReceiver.decodedIRData.command;
    Serial.print("IR Command received: 0x");
    Serial.println(receivedCommand, HEX);

    // Special FUNC command for thank you message
    if (receivedCommand == CMD_FUNC)
    {
      Serial.println("Special message: ДЯКУЮ!!!");
      setRGBColor(1, 0, 1); // Green LED
      beepBuzzer(3, 80);    // Three quick beeps
      startScrolling("ПОДЄКУВАВ))");
    }
    else
    {
      irController.handleCommand(receivedCommand);
    }

    IrReceiver.resume();
  }

  // Update non-blocking operations
  updateBuzzer();
  updateScroll();

  delay(10);
}