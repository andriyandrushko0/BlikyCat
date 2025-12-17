# Scrolli 😺 – The Chatty LED Matrix

A tiny, loud-mouthed Arduino project that **scrolls jokes, shouts messages, and reacts to an IR remote** on a **96×16 MAX7219 LED matrix**.  
It supports **Cyrillic & English text**, adjustable **brightness and scroll speed**, plus **RGB LED moods** and cheerful **beep-boop buzzer feedback**.

---

## ✨ Features

* 96×16 LED matrix display (12×2 MAX7219 modules)
* Smooth scrolling text
* Cyrillic + Latin font support
* IR remote control (modes, brightness, speed, power)
* RGB LED status indicator
* Buzzer feedback (non-blocking)
* Adjustable scroll speed and brightness

---

## 🧰 Hardware Requirements

* Arduino **Mega 2560** (recommended)
* 12× MAX7219 LED matrix modules (8×8)
* IR receiver (e.g. VS1838B / KY-022)
* IR remote (NEC-compatible)
* RGB LED (common cathode or anode)
* Active or passive buzzer
* External 5V power supply for matrix (recommended)

---

## 🔌 Pin Configuration

| Component       | Arduino Pin |
| --------------- | ----------- |
| MAX7219 CS      | 53          |
| IR Receiver     | 2           |
| Buzzer          | 3           |
| RGB LED – Red   | 4           |
| RGB LED – Green | 5           |
| RGB LED – Blue  | 6           |

SPI pins are used automatically by the Arduino Mega:

* MOSI → 51
* SCK  → 52

---

## 📚 Required Libraries

Install via Arduino Library Manager (tested versions):

* **IRremote – v4.2.0+**
* **Adafruit GFX Library – v1.11.9+**
* **Max72xxPanel – v1.0.2+**

> ⚠️ Newer versions should work, but these versions were used during development and testing.

Custom project files:

* `bitmap_font.h / .cpp` – custom font with Cyrillic support
* `ir_controller.h / .cpp` – IR command handling, modes, callbacks

---

## 🖥 Display Configuration

* Matrix size: **12 × 2 modules** (96×16 pixels)
* Upper and lower rows use different rotation
* Second row is mirrored for proper wiring layout

Display parameters:

```cpp
const int numberOfHorizontalDisplays = 12;
const int numberOfVerticalDisplays = 2;
```

---

## 🎮 IR Remote Control

The system supports multiple **modes**, each mapped to an IR command.
Each mode displays a predefined scrolling message.

Additional controls:

* Power ON / OFF
* Brightness adjustment
* Scroll speed adjustment
* Special **FUNC** command for a custom message

---

## 🚦 Status Indicators

### RGB LED

| State   | Color   |
| ------- | ------- |
| OFF     | Red     |
| ACTIVE  | Blue    |
| Special | Magenta |

### Buzzer

* 1 beep – Power OFF
* 2 beeps – Power ON
* 3 short beeps – Special command

Buzzer logic is **non-blocking** and does not interrupt scrolling.

---

## ⚙️ Scroll Speed & Brightness

Scroll speed range:

```cpp
minScrollSpeed = 60;
maxScrollSpeed = 15;
```

Brightness is controlled via:

```cpp
matrix.setIntensity(0–15);
```

---

## ▶️ How to Upload

1. Install required libraries
2. Open `main.ino`
3. Select **Arduino Mega 2560**
4. Connect external power for LED matrix
5. Upload the sketch

---

## ⚠️ Notes

* Do **not** power all MAX7219 modules from Arduino 5V
* Use a **separate 5V supply** with common GND
* Long chains may require signal integrity tuning

---

## 📄 License

MIT License

---

## 🤝 Contributions

Pull requests, improvements, and refactoring are welcome.
