# EyeBlink Assistive Communicator

An ESP32-based text input prototype. An IR sensor mounted on glasses detects eye blinks, which are decoded using tap code. Text is displayed on a 16x2 LCD and sent over Wi-Fi.

## Hardware

- ESP32 development board
- Digital-output IR sensor
- 16x2 I2C LCD
- Eyeglass frame

| Signal | GPIO |
| --- | --- |
| IR sensor OUT | 18 |
| LCD SDA | 21 |
| LCD SCL | 22 |

Connect the grounds together. ESP32 GPIOs are not 5 V tolerant; check sensor output and I2C pull-up voltages and use level shifting where required.

## Tap code

The first group of blinks selects a row and the second selects a column.

| Row / Col | 1 | 2 | 3 | 4 | 5 |
| --- | --- | --- | --- | --- | --- |
| 1 | A | B | C/K | D | E |
| 2 | F | G | H | I | J |
| 3 | L | M | N | O | P |
| 4 | Q | R | S | T | U |
| 5 | V | W | X | Y | Z |

Two blinks, a pause, then three blinks produce H. C and K share a position; the decoder returns C. Debouncing prevents one sustained blink from being counted repeatedly.

## Setup

The [reference sketch](firmware/EyeBlinkTapCode/EyeBlinkTapCode.ino) reconstructs the original project and uses an ESP32 access point with a browser-based receiver.

1. Install the ESP32 board package and LiquidCrystal_I2C library in Arduino IDE.
2. Check the sensor polarity, timing, LCD address (default 0x27) and Wi-Fi password.
3. Upload and test with a simulated digital sensor input.
4. Connect to the ESP32 access point and open the address printed in the serial monitor (normally http://192.168.4.1).

The LCD shows the last 32 characters.

## Limitations

The repository sketch has not been compiled or tested on the original hardware. Natural blinks and sensor alignment can cause false inputs; accuracy and latency have not been measured. Eye-facing IR exposure must be verified safe before use. This prototype is not a validated medical or emergency communication device. The HTTP receiver is unencrypted; use non-sensitive test text.
