//
// Nabby-tiny-blink ESP32 based by RKB

//
// Copyright 2022, Raj Bose
//
// This file is part of Nabby-tiny.
// Nabby-tiny is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// Nabby-tiny is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
// You should have received a copy of the GNU General Public License along with Nabby-tiny. If not, see <https://www.gnu.org/licenses/>.
//

#include <HardwareSerial.h>
#include <WiFi.h>
#include <WiFiMulti.h>
#include <AsyncUDP.h>
#include <Secret.h>
#include <ESPmDNS.h>

#include <DynamicCommandParser.h>
#include <Parsers.h>
#include <Weather.h>

#include <Nabby.h>

#define VERSION "6Dec2026"
String version;

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

#include <Grobot_Animations.h>
// #include <SPI.h>

#define TFT_MOSI D10
#define TFT_SCK D8
#define TFT_CS D1
#define TFT_DC D2
#define TFT_RST D3

#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 240

#define BLACK 0x0000
#define WHITE 0xFFFF
#define RED 0xF800
#define GREEN 0x07E0
#define BLUE 0x001F
#define YELLOW 0xFFE0
#define CYAN 0x07FF
#define MAGENTA 0xF81F
#define TFT_GREY 0x5AEB

// The Adafruit_ST7789 library is used for the 240x240 color TFT display with ST7789 controller, connected to the XIAO ESP32C6 board via SPI
// Display type is: 1.3 inch IPS-TFT Display 240*240 pixels - SPI - ST7789V3 - 3.3V (Tinytronics) .
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
GFXcanvas1 canvas(240, 120); // Create a canvas for drawing graphics

// Initialize GrobotEyes(eyeColor, backgroundColor)
// 0x97E0 is some kind of Green(looked good to me), 0x0000 is Black
GrobotEyes eyes(WHITE, BLACK);
//GrobotEyes eyes(0x97E0, 0x0000);

uint32_t lastMoodSwitch = 0;
uint32_t moodSwitchInterval = 5000;
int moodIndex = 0; // using a consistent index name

// Initialize the command parsers using the start, end, delimiting characters
// A seperate parser is instantiated for UDP. This is strictly not neccesry, but had advantages like:
//    - the udp parser can have different commands (or delimiting chars) then the serial parser, or a subset/superset of commands
//    - with one parser there is a very small chance serial commands mix up with udp commands. Seperation resolves this
// Downside is memory space.
//
DynamicCommandParser dcp_ser('/', 0x0D, ','); // parser for serial
DynamicCommandParser dcp_udp('/', 0x0D, ','); // parser for udp

AsyncUDP udp;
WiFiMulti wifiMulti;

bool connectWifi()
{
  WiFi.mode(WIFI_STA); // Set WiFi to station mode and disconnect from an AP if it was previously connected
  WiFi.disconnect();
  delay(100);

  wifiMulti.addAP(SSID1, PSW1);
  // wifiMulti.addAP(SSID2, PSW2); // more routers can be registered, strongest RSSI will be selected. SSID needs definition in secret.h
  // wifiMulti.addAP(SSID3, PSW3); // more routers can be registered, strongest RSSI will be selected. SSID needs definition in secret.h

  Serial.print("Connecting Wifi -");
  const unsigned long wifiTimeout = millis() + 20000;
  while (wifiMulti.run() != WL_CONNECTED)
  {
    if (millis() >= wifiTimeout)
    {
      Serial.println(" timeout");
      return false;
    }
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected to network");

  Serial.print("WiFi connected: ");
  Serial.print(WiFi.SSID());
  Serial.print(";   IP addr: ");
  Serial.println(WiFi.localIP());
  return true;
}

void handleUdp()
{
  if (udp.listen(1235))
  {
    udp.onPacket([](AsyncUDPPacket packet)
                 {
                   //  Serial.printf("udp rcv: %s\n",(char *)packet.data());
                   dcp_udp.append(&packet);
                   //                  dcp_udp.append(&packet);
                   //      String reply = dcp_udp.append(myString);
                 });
  }
}

#define EYE_WIDTH 3
#define EYE_HEIGHT 6

#define LEFT_EYE_X 32
#define LEFT_EYE_Y 68
#define RIGHT_EYE_X (LEFT_EYE_X + 16)
#define RIGHT_EYE_Y 68

#define NOSE_X (LEFT_EYE_X + 8)
#define NOSE_Y 80
/*
void eyes(int mood)
{
  char *TextString;

  u8g2.setDrawColor(1);1000
  u8g2.drawBox(LEFT_EYE_X - 4, LEFT_EYE_Y - 6, 30, 15); // draw a filled box to clear the eyes
  u8g2.setDrawColor(0);                                 // set draw color to black for the eyes

  switch (mood)
  {
  case 0: // normal
    u8g2.drawFilledEllipse(LEFT_EYE_X, LEFT_EYE_Y, EYE_WIDTH, EYE_HEIGHT);
    u8g2.drawFilledEllipse(RIGHT_EYE_X, RIGHT_EYE_Y, EYE_WIDTH, EYE_HEIGHT);
    TextString = "NORMAL";
    break;

  case 1: // BLINK
    u8g2.drawFilledEllipse(LEFT_EYE_X, LEFT_EYE_Y, EYE_WIDTH, 2);
    u8g2.drawFilledEllipse(RIGHT_EYE_X, RIGHT_EYE_Y, EYE_WIDTH, EYE_HEIGHT);

    TextString = "BLINK";
    break;

  case 2: // sleepy
    u8g2.drawFilledEllipse(LEFT_EYE_X, LEFT_EYE_Y, EYE_WIDTH, 2);
    u8g2.drawFilledEllipse(RIGHT_EYE_X, RIGHT_EYE_Y, EYE_WIDTH, 2);

    TextString = "SLEEPY";
    break;

  case 3: // down
    u8g2.drawFilledEllipse(LEFT_EYE_X, LEFT_EYE_Y, EYE_WIDTH, EYE_HEIGHT, U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
    u8g2.drawFilledEllipse(RIGHT_EYE_X, RIGHT_EYE_Y, EYE_WIDTH, EYE_HEIGHT, U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
    TextString = "DOWN";
    break;

  case 4: // angry
    u8g2.drawFilledEllipse(LEFT_EYE_X, LEFT_EYE_Y, EYE_WIDTH, EYE_HEIGHT);
    u8g2.drawFilledEllipse(RIGHT_EYE_X, RIGHT_EYE_Y, EYE_WIDTH, EYE_HEIGHT);
    u8g2.setDrawColor(1);
    u8g2.drawTriangle(
        LEFT_EYE_X - EYE_WIDTH - 1, LEFT_EYE_Y - EYE_HEIGHT,
        LEFT_EYE_X + EYE_WIDTH + 1, LEFT_EYE_Y - EYE_HEIGHT,
        LEFT_EYE_X + EYE_WIDTH + 1, LEFT_EYE_Y + 2);
    u8g2.drawTriangle(
        RIGHT_EYE_X - EYE_WIDTH - 1, RIGHT_EYE_Y - EYE_HEIGHT,
        RIGHT_EYE_X + EYE_WIDTH + 1, RIGHT_EYE_Y - EYE_HEIGHT,
        RIGHT_EYE_X - EYE_WIDTH - 1, RIGHT_EYE_Y + 2);
    TextString = "ANGRY";
    break;

  case 5: // sad
    u8g2.drawFilledEllipse(LEFT_EYE_X, LEFT_EYE_Y, EYE_WIDTH, EYE_HEIGHT);
    u8g2.drawFilledEllipse(RIGHT_EYE_X, RIGHT_EYE_Y, EYE_WIDTH, EYE_HEIGHT);
    u8g2.setDrawColor(1);
    u8g2.drawTriangle(
        LEFT_EYE_X - EYE_WIDTH - 1, LEFT_EYE_Y + 2,
        LEFT_EYE_X - EYE_WIDTH - 1, LEFT_EYE_Y - EYE_HEIGHT,
        LEFT_EYE_X + EYE_WIDTH + 1, LEFT_EYE_Y - EYE_HEIGHT);#define TFT_GREY 0x5AEB // New colour
    u8g2.drawTriangle(
        RIGHT_EYE_X + EYE_WIDTH + 1, RIGHT_EYE_Y + 2,
        RIGHT_EYE_X + EYE_WIDTH + 1, RIGHT_EYE_Y - EYE_HEIGHT,
        RIGHT_EYE_X - EYE_WIDTH - 1, RIGHT_EYE_Y - EYE_HEIGHT);
    TextString = "SAD";
    break;

  case 6: // develish
    u8g2.drawFilledEllipse(LEFT_EYE_X, LEFT_EYE_Y, EYE_WIDTH, EYE_HEIGHT);
    u8g2.drawFilledEllipse(RIGHT_EYE_X, RIGHT_EYE_Y, EYE_WIDTH, EYE_HEIGHT);
    u8g2.setDrawColor(1);
    u8g2.drawTriangle(
        LEFT_EYE_X - EYE_WIDTH - 1, LEFT_EYE_Y - EYE_HEIGHT - 1,
        LEFT_EYE_X + EYE_WIDTH + 1, LEFT_EYE_Y - EYE_HEIGHT - 1,
        LEFT_EYE_X + EYE_WIDTH + 1, LEFT_EYE_Y + EYE_HEIGHT + 1);
    u8g2.drawTriangle(
        RIGHT_EYE_X - EYE_WIDTH - 1, RIGHT_EYE_Y - EYE_HEIGHT - 1,
        RIGHT_EYE_X + EYE_WIDTH + 1, RIGHT_EYE_Y - EYE_HEIGHT - 1,
        RIGHT_EYE_X - EYE_WIDTH - 1, RIGHT_EYE_Y + EYE_HEIGHT + 1);
    TextString = "DEVELISH";
    break;
#include <Grobot_Animations.h>
  default:
    break;
  }
  // nose
  u8g2.setDrawColor(0);
  u8g2.drawFilledEllipse(NOSE_X, NOSE_Y, 2, 4);

// text
#define txt_X 21
#define txt_Y 12
  u8g2.setDrawColor(0);                 // set draw color to black for the eyes and text
  u8g2.drawBox(0, 0, SCREEN_WIDTH, txt_Y + 5); // clear the entire text area at the top of the display
  u8g2.setDrawColor(1);
  // u8g2.setFont(u8g2_font_7x13_tf);
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(txt_X, txt_Y, TextString);

  u8g2.sendBuffer();
}
*/

void setup()
{
  version = VERSION;
  Serial.begin(115200); // debug interface
  Serial.print("\nNabby-tiny-blink is starting\n");

  connectWifi(); // connect to WiFi access point
                 //  delay(2000);

  // Add the parser commands to the DynamicCommandParser
  dcp_ser.addParser("inf", getInfo);
  dcp_ser.addParser("hlp", printHelp);
  dcp_ser.addParser("mvp", multipleVariableParser);
  printParserCommands();

  dcp_udp.addParser("inf", getInfo);

  // gpio_set_drive_capability(GPIO_NUM_22, GPIO_DRIVE_CAP_2); // Set GPIO22 drive capability to default (medium)
  //  gpio_set_drive_capability(GPIO_NUM_23, GPIO_DRIVE_CAP_2); // Set GPIO23 drive capability to default (medium)

  pinMode(LED_BUILTIN, OUTPUT); // GPIO2 is connected to the on-board LED on the XIAO ESP32C6 board
  // pinMode(21, OUTPUT);          // GPIO21 is connected to the external LED connected to the XIAO ESP32C6 board

  pinMode(A0, INPUT); // Configure A0 as ADC input for Battery measurement

  tft.init(SCREEN_WIDTH, SCREEN_HEIGHT);
  tft.fillScreen(BLACK);
  tft.setRotation(1);

  tft.setTextSize(2);
  tft.setCursor(50, 200);
  tft.setTextColor(WHITE, BLACK);
  tft.println("Nabby-tiny");


  //  tft.drawBitmap(2, 30, nabbyBW180x297, 180, 297, WHITE);
  // sets initial emotion to be neutral
 // eyes.setEmotion(MOOD_NEUTRAL);

  get_weather_data(); // get the weather data from the open-meteo API
  Serial.println("end of setup()");
}

void moodSwitch(void)
{
  // Switch through built-in moods
  // static const MoodData moods[] = {MOOD_NEUTRAL, MOOD_HAPPY, MOOD_ANGRY, MOOD_SAD, MOOD_WINK};
  // const int numMoods = sizeof(moods)/sizeof(moods[0]);
  // moodIndex = (moodIndex + 1) % numMoods;

  // eyes.setEmotion(moods[moodIndex]);
  // eyes.lookAt(random(-30, 31), random(-20, 21));

  // lastMoodSwitch = millis();
  // moodSwitchInterval = random(5000, 8000);

  static int stage = 0;
  stage++;
  if (stage > 3)
    stage = 0;

  switch (stage)
  {
  case 0:
    // 1. Standard Symmetric Mood
    eyes.setEmotion(MOOD_NEUTRAL);
    Serial.println("Mood: (Neutral,Neutral)");
    break;

  case 5:
    // 2. Asymmetric Mood: The "Wink"
    // Left eye stays Neutral, Right eye uses our new Closed struct
    eyes.setEmotion(MOOD_NEUTRAL, MOOD_WINK);
    Serial.println("Mood: (Neutral,Wink)");
    break;

  case 1:
    eyes.setEmotion(MOOD_ANGRY);
    Serial.println("Mood: (ANGRY,ANGRY)");
    // Make the robot look "Confused" (Happy Left, Sad Right)
    //    eyes.setEmotion(MOOD_HAPPY, MOOD_SAD);
    //    Serial.println("Mood: (Happy,Sad) = confused");
    break;

  case 2:
    eyes.setEmotion(MOOD_NEUTRAL);
    Serial.println("Mood: (Neutral,Neutral)");
    break;

  case 3:
    eyes.setEmotion(MOOD_SAD);
    Serial.println("Mood: (Sad,Sad)");
    break;
  }
}

int i = 0;
char c;

void loop()
{
  static unsigned long lastChange = 0;
  static unsigned char toggle = 0;

  if (millis() - lastChange > 3000)
  {
    lastChange = millis();

    moodSwitch(); // Cycle moods

    if (toggle == 0)
    {
      digitalWrite(LED_BUILTIN, HIGH);
      // digitalWrite(21, HIGH);
      toggle = 1;
    }
    else
    {
      digitalWrite(LED_BUILTIN, LOW);
      // digitalWrite(21, LOW);
      toggle = 0;
    }
    uint32_t Vbatt = 0;
    for (int ii = 0; ii < 16; ii++)
    {
      Vbatt += analogReadMilliVolts(A0); // Read and accumulate ADC voltage
    }
    float Vbattf = 2 * Vbatt / 16 / 1000.0; // Adjust for 1:2 divider and convert to volts

#define BATT_MIN 3.3
#define BATT_MAX 4.2
    int barWidth = ((Vbattf - BATT_MIN) / (BATT_MAX - BATT_MIN)) * (SCREEN_WIDTH - 10); // Calculate the width of the battery bar based on voltage

    // Serial.printf("Battery Voltage: %.3f V   %d\n", Vbattf, barWidth);              // Output voltage to 3 decimal places
  }
  // This calculates physics AND pushes the sprite to the physical screen
  eyes.renderEmotions(canvas);

  while (Serial.available() > 0)
  {
    c = Serial.read();
    Serial.print(c);
    dcp_ser.appendChar(c);
  }
  handleUdp(); // handle and parse commands received via UDP
}
