# EyeBlink Assistive Communicator

This project uses eye blinks as an input method for text communication. An IR sensor mounted on a pair of glasses detects blinks, and an ESP32 converts them into letters using tap code. The decoded text is shown on a 16x2 LCD and sent over Wi-Fi to another device.

The idea was to provide a hands-free way of entering text for people with limited motor control.

## Hardware

- ESP32 development board
- IR sensor with digital output
- 16x2 LCD with I2C module
- Eyeglass frame
- Wi-Fi-enabled receiving device

## How it works

The first group of blinks selects a row and the second selects a column. A pause separates the two groups.

| Row / Col | 1 | 2 | 3 | 4 | 5 |
| --- | --- | --- | --- | --- | --- |
| 1 | A | B | C/K | D | E |
| 2 | F | G | H | I | J |
| 3 | L | M | N | O | P |
| 4 | Q | R | S | T | U |
| 5 | V | W | X | Y | Z |

For example, two blinks followed by a pause and three more blinks give **H**. C and K share a position; the decoder returns C.

The ESP32 counts changes in the sensor output rather than counting every reading while the eye is closed. A debounce interval helps reject short signal fluctuations.

## Wiring

Pin assignments in the reference sketch:

| Signal | ESP32 GPIO |
| --- | --- |
| IR sensor OUT | 18 |
| LCD SDA | 21 |
| LCD SCL | 22 |

Connect grounds together. Check the sensor output and LCD I2C pull-up voltages before connecting them to the ESP32. Its GPIO pins are not 5 V tolerant; use level shifting where required.

## Running the sketch

The [Arduino sketch](firmware/EyeBlinkTapCode/EyeBlinkTapCode.ino) is a reconstruction of the project for this repository, not a copy of the original tested firmware. It uses a local Wi-Fi access point and a browser as an example receiver.

1. Install the ESP32 board package and a compatible LiquidCrystal_I2C library in Arduino IDE.
2. Open the sketch, select the ESP32 board and check the pin assignments.
3. Adjust the sensor polarity, blink timing and LCD address (0x27 by default) as needed. Change the example Wi-Fi password.
4. Upload and test using a simulated digital sensor input first.
5. Connect a phone or laptop to the ESP32 access point and open the IP address printed in the serial monitor (normally http://192.168.4.1).

The receiver page updates as new characters arrive. The LCD displays the last 32 characters.

## Notes

Natural blinks and changes in sensor position can interfere with input. A deliberate start gesture, individual calibration and a way to erase characters would be useful improvements.

The reference sketch has not been compiled or tested on the original hardware. No accuracy or latency measurements are included. Before using an eye-facing IR sensor, verify that its optical exposure is safe for that application. This is a student prototype, not a validated medical or emergency communication device. The example local HTTP connection is unencrypted; use non-sensitive test text.
