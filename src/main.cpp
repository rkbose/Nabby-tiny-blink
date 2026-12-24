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

#define VERSION "24Dec2026"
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
// GrobotEyes eyes(0x97E0, 0x0000);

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

void weathertext(void)
{
  tft.setTextSize(2);
  tft.setTextColor(WHITE, BLACK);

  tft.setCursor(0, 0);
  tft.printf("%.1fC", temperature_array[0]);
  tft.setCursor(0, 25);
  tft.printf("%.1fmm", rain_array[0]);

  tft.setCursor(80, 0);
  tft.printf("%.1fC", temperature_array[1]);
  tft.setCursor(80, 25);
  tft.printf("%.1fmm", rain_array[1]);

  tft.setCursor(170, 0);
  tft.printf("%.1fC", temperature_array[2]);
  tft.setCursor(170, 25);
  tft.printf("%.1fmm", rain_array[2]);
}

void weathericons(void)
{
  // Draw weather icons based on weather codes
  for (int i = 0; i < 3; i++)
  {
    int x = i * 80 + 5;
    int y = 50;

    switch (weather_code_array[i])
    {
    case 0:
      tft.drawRGBBitmap(x, y, epd_bitmap_Clear_day70x70, 70, 70);
      break;
    case 1:
    case 2:
      tft.drawRGBBitmap(x, y, epd_bitmap_Partly_cloudy_day70x70, 70, 70);
      break;
    case 3:
      tft.drawRGBBitmap(x, y, epd_bitmap_Overcast70x70, 70, 70);
      break;
    case 45:
    case 48:
      tft.drawRGBBitmap(x, y, epd_bitmap_Overcast_fog70x70, 70, 70);
      break;
    case 51:
    case 53:
    case 55:
      tft.drawRGBBitmap(x, y, epd_bitmap_Overcast_drizzle70x70, 70, 70);
      break;
    case 61:
    case 63:
    case 65:
      tft.drawRGBBitmap(x, y, epd_bitmap_Umbrella70x70, 70, 70);
      break;
    case 71:
    case 73:
    case 75:
      tft.drawRGBBitmap(x, y, epd_bitmap_Overcast_snow70x70, 70, 70);
      break;
    case 80:
    case 81:
    case 82:
      tft.drawRGBBitmap(x, y, epd_bitmap_Umbrella70x70, 70, 70);
      break;
    default:
      tft.drawRGBBitmap(x, y, epd_bitmap_Thunderstorms70x70, 70, 70);
      break;
    }
  }
}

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
  //  gpio_set_drive_cOTA_0 and OTA_1, apability(GPIO_NUM_23, GPIO_DRIVE_CAP_2); // Set GPIO23 drive capability to default (medium)

  pinMode(LED_BUILTIN, OUTPUT); // GPIO2 is connected to the on-board LED on the XIAO ESP32C6 board
  // pinMode(21, OUTPUT);          // GPIO21 is connected to the external LED connected to the XIAO ESP32C6 board

  pinMode(A0, INPUT); // Configure A0 as ADC input for Battery measurement

  get_weather_data(); // get the weather data from the open-meteo API

  tft.init(SCREEN_WIDTH, SCREEN_HEIGHT);
  tft.fillScreen(BLACK);
  tft.setRotation(0);

  tft.setTextSize(2);
  // tft.setCursor(30, 70);
  tft.setTextColor(WHITE, BLACK);
  // tft.println("Nabby-tiny");

  weathertext();
  weathericons();

  /*
  tft.drawRGBBitmap(5, 50, epd_bitmap_Umbrella88x88, 70, 70);
  // tft.drawBitmap(5,50, epd_bitmap_umbrella88x88, 88, 88, WHITE);

  tft.drawRGBBitmap(85, 50, epd_bitmap_Clear_night70x70, 70, 70);

  // tft.drawRGBBitmap(85, 50, epd_bitmap_Clear_Day70x70, 70, 70);
  //  tft.drawRGBBitmap(165, 50, epd_bitmap_Extreme_Rain70x70, 70, 70);

  // tft.drawRGBBitmap(165, 50, epd_bitmap_partly_cloudy_day70x70, 70, 70);
  // tft.drawRGBBitmap(165, 50, epd_bitmap_overcast_fog70x70, 70, 70);

  tft.drawRGBBitmap(165, 50, epd_bitmap_Thunderstorms70x70, 70, 70);
*/
  // tft.drawRGBBitmap(165, 50, epd_bitmap_overcast_snow70x70 , 70, 70);
  // tft.drawRGBBitmap(165, 50, epd_bitmap_overcast70x70 , 70, 70);

  // tft.drawRGBBitmap(150, 60, epd_bitmap_Extreme_Rain50x50, 50, 50);

  // tft.drawBitmap(2, 30, nabbyBW180x297, 180, 297, WHITE);

  // tft.drawBitmap(2, 100, Clear_Day_bits128x128, 128, 128, WHITE);
  //   tft.drawBitmap(2, 30, nabbyBW180x297, 180, 297, WHITE);
  //  sets initial emotion to be neutral
  // eyes.setEmotion(MOOD_NEUTRAL);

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
    // Serial.println("Mood: (Neutral,Neutral)");
    break;

  case 4:
    // 2. Asymmetric Mood: The "Wink"
    // Left eye stays Neutral, Right eye uses our new Closed struct
    eyes.setEmotion(MOOD_NEUTRAL, MOOD_WINK);
    // Serial.println("Mood: (Neutral,Wink)");
    break;

  case 1:
    eyes.setEmotion(MOOD_ANGRY);
    // Serial.println("Mood: (ANGRY,ANGRY)");
    // Make the robot look "Confused" (Happy Left, Sad Right)
    //    eyes.setEmotion(MOOD_HAPPY, MOOD_SAD);
    //    Serial.println("Mood: (Happy,Sad) = confused");
    break;

  case 2:
    eyes.setEmotion(MOOD_NEUTRAL);
    // Serial.println("Mood: (Neutral,Neutral)");
    break;

  case 3:
    eyes.setEmotion(MOOD_SAD);
    // Serial.println("Mood: (Sad,Sad)");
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
