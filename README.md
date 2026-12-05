# EyeBlink Assistive Communicator

An IR sensor mounted on a pair of glasses picks up blinks, and an
ESP32 turns them into letters using tap code. Text shows up on a 16x2 LCD and on a web
page served over the ESP32's own Wi-Fi, so someone nearby can read it on their phone.

I built this as a hands-free way to type for people with limited motor control.

## Parts

- ESP32 dev board
- IR sensor module with a digital output
- 16x2 LCD with an I2C backpack
- Eyeglass frame to mount the sensor on
- A phone or laptop to read the text (optional)

## Wiring

| From | ESP32 |
| --- | --- |
| IR sensor OUT | GPIO18 |
| LCD SDA | GPIO21 |
| LCD SCL | GPIO22 |
| GND (both) | GND |

The ESP32's pins are 3.3 V only. If the sensor or the LCD backpack runs at 5 V, check what
voltage its output and I2C pull-ups sit at before connecting, and level shift if needed.

## Tap code

Blink a number of times to pick the row, pause for a second, then blink again to pick the column.

|   | 1 | 2 | 3 | 4 | 5 |
| --- | --- | --- | --- | --- | --- |
| **1** | A | B | C/K | D | E |
| **2** | F | G | H | I | J |
| **3** | L | M | N | O | P |
| **4** | Q | R | S | T | U |
| **5** | V | W | X | Y | Z |

So **H** is 2 blinks, pause, 3 blinks. C and K share a cell and it always types C.

Holding your eye closed counts as one blink, since the code counts closings rather than
how long the sensor stays active. If you pick a row and then don't blink for 8 seconds,
the row is dropped and you start over. More than 5 blinks in a group is ignored.

## Setup

1. In Arduino IDE, install the ESP32 board package and the `LiquidCrystal I2C` library.
2. Open [`firmware/EyeBlinkTapCode/EyeBlinkTapCode.ino`](firmware/EyeBlinkTapCode/EyeBlinkTapCode.ino).
3. Change the Wi-Fi password at the top of the sketch (it needs at least 8 characters).
4. Upload, then open the serial monitor at 115200. Each row and letter gets printed there,
   which makes it easy to test with a jumper wire before the sensor goes on the glasses.
5. Join the `EyeBlink` Wi-Fi network on your phone and open http://192.168.4.1.

The page refreshes on its own as letters come in. The LCD shows the last 32 characters.

## Tuning

All of these are at the top of the sketch:

| Setting | Default | What it does |
| --- | --- | --- |
| `activeState` | `LOW` | Sensor output level when the eye is closed. Flip to `HIGH` if your module is the other way round |
| `debounceTime` | 50 ms | How long a change has to last to count, filters out flicker |
| `groupPause` | 1000 ms | Gap that ends a group of blinks |
| `rowTimeout` | 8000 ms | How long it waits for the column after picking a row |
| `lcdAddress` | `0x27` | Some backpacks use `0x3F` |

Natural blinks can trigger false inputs. Adjust timing and test with simulated digital input before evaluating any eye-facing sensor.

## Status and limitations

The sketch here is a rewrite of the original project, not the exact firmware from the
build, and it hasn't been run on the original hardware yet. CI checks that it compiles
for the ESP32. A desktop simulation was reported to decode HELLO, reject a 20 ms glitch and discard an incomplete row after timeout; these are not hardware results. Treat the timing values as a starting point.

Things it doesn't do yet:

- No space or backspace, so a mistake stays on screen
- No start gesture, so an involuntary blink can start a letter
- No per-user calibration

It's a student prototype, not a medical or emergency communication device. The web page is
plain HTTP on a local network, so don't type anything private. Verify safe optical exposure before placing any powered IR sensor near an eye.
