/*
  EyeBlink tap-code communicator - ESP32

  IR blink sensor -> tap code -> 16x2 I2C LCD + local Wi-Fi page

  Wiring:
  IR sensor OUT -> GPIO18
  LCD SDA       -> GPIO21
  LCD SCL       -> GPIO22

  Blink N times, pause, blink M times -> letter at row N, column M.
  Open http://192.168.4.1 after joining the "EyeBlink" network.

  Libraries: ESP32 board package, LiquidCrystal_I2C
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <WebServer.h>

// ===== PINS =====

const int irPin = 18;
const int sdaPin = 21;
const int sclPin = 22;
const uint8_t lcdAddress = 0x27;

// ===== TIMING =====

const int activeState = LOW;            // sensor output level while the eye is closed
const unsigned long debounceTime = 50;  // ms an edge has to hold before it counts
const unsigned long groupPause = 1000;  // ms gap that ends a row or column group
const unsigned long rowTimeout = 8000;  // ms to wait for the column before giving up
const unsigned int maxChars = 256;      // text kept in memory for the web page

// ===== WI-FI =====

const char *ssid = "EyeBlink";
const char *password = "ChangeThis123";  // change before use, 8+ characters

LiquidCrystal_I2C lcd(lcdAddress, 16, 2);
WebServer server(80);

// C and K share a cell
const char letters[5][5] = {
  {'A', 'B', 'C', 'D', 'E'},
  {'F', 'G', 'H', 'I', 'J'},
  {'L', 'M', 'N', 'O', 'P'},
  {'Q', 'R', 'S', 'T', 'U'},
  {'V', 'W', 'X', 'Y', 'Z'}
};

int rawState, stableState;
int blinkCount = 0;
int row = 0;
unsigned long stateChanged = 0;
unsigned long lastBlink = 0;
unsigned long rowSelected = 0;
String message;
bool wifiReady = false;

const char receiverPage[] = R"HTML(
<!doctype html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>EyeBlink Receiver</title>
</head>
<body>
  <h2>Received text</h2>
  <pre id="text" style="white-space:pre-wrap;font-size:1.5rem"></pre>
  <script>
    async function update() {
      try {
        const response = await fetch('/text', {cache: 'no-store'});
        if (response.ok) {
          document.getElementById('text').textContent = await response.text();
        }
      } catch (error) {
        // Try again if the connection drops.
      }
      setTimeout(update, 300);
    }
    update();
  </script>
</body>
</html>
)HTML";

void displayText() {
  unsigned int start = message.length() > 32 ? message.length() - 32 : 0;
  String text = message.substring(start);

  while (text.length() < 32) text += ' ';

  lcd.setCursor(0, 0);
  lcd.print(text.substring(0, 16));
  lcd.setCursor(0, 1);
  lcd.print(text.substring(16, 32));
}

void decodeGroup(unsigned long now) {
  int count = blinkCount;
  blinkCount = 0;

  if (count < 1 || count > 5) {
    row = 0;
    Serial.println("Invalid blink count");
    return;
  }

  if (row == 0) {
    row = count;
    rowSelected = now;
    Serial.print("Row: ");
    Serial.println(row);
  } else {
    char letter = letters[row - 1][count - 1];
    row = 0;

    if (message.length() >= maxChars) message.remove(0, 1);
    message += letter;
    Serial.println(message);
    displayText();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(irPin, INPUT);
  rawState = stableState = digitalRead(irPin);
  stateChanged = millis();

  Wire.begin(sdaPin, sclPin);
  lcd.init();
  lcd.backlight();
  lcd.print("Blink code ready");

  // Local Wi-Fi receiver; an internet connection is not needed.
  WiFi.mode(WIFI_AP);
  wifiReady = WiFi.softAP(ssid, password);

  if (wifiReady) {
    Serial.print("Receiver: http://");
    Serial.println(WiFi.softAPIP());

    server.on("/", HTTP_GET, []() {
      server.send(200, "text/html", receiverPage);
    });

    server.on("/text", HTTP_GET, []() {
      server.sendHeader("Cache-Control", "no-store");
      server.send(200, "text/plain", message);
    });

    server.begin();
  } else {
    Serial.println("Wi-Fi failed; LCD remains available.");
  }
}

void loop() {
  unsigned long now = millis();
  int reading = digitalRead(irPin);

  if (reading != rawState) {
    rawState = reading;
    stateChanged = now;
  }

  // A pending active edge belongs to the group based on its onset time,
  // not the time at which the debounce interval finishes.
  bool pendingBlink = rawState == activeState && rawState != stableState;
  unsigned long eventTime = pendingBlink ? stateChanged : now;

  if (blinkCount > 0 && eventTime - lastBlink >= groupPause) {
    decodeGroup(eventTime);
  }

  if (row != 0 && blinkCount == 0 && eventTime - rowSelected >= rowTimeout) {
    row = 0;
    Serial.println("Row selection timed out");
  }

  if (rawState != stableState && now - stateChanged >= debounceTime) {
    stableState = rawState;

    if (stableState == activeState) {
      if (blinkCount < 6) blinkCount++;
      lastBlink = stateChanged;
    }
  }

  if (wifiReady) server.handleClient();
}
