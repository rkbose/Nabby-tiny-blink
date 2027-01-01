//
// Nabby-tiny-blink ESP32 based by RKB
// Copyright 2022, Raj Bose
//
// This file is part of Nabby-tiny.
// Nabby-tiny is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// Nabby-tiny is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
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

#define VERSION "01Jan2027"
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

#define BATT_MIN 3.3 // calibration value for minimum battery voltage
#define BATT_MAX 4.2 // calibration value for maximum battery voltage
#define BAR_POS 220  // position of the battery bar

#define BLACK 0x0000
#define WHITE 0xFFFF
#define RED 0xF800
#define GREEN 0x07E0
#define BLUE 0x001F
#define YELLOW 0xFFE0
#define ORANGE 0xFD20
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

// uint32_t lastMoodSwitch = 0;
// uint32_t moodSwitchInterval = 5000;
// int moodIndex = 0; // using a consistent index name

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


#define WEATHER_TEXT_Y1 5
#define WEATHER_TEXT_Y2 35

void weathertext(void)
{
  tft.fillRect(0, 0, 240, 55, BLACK);

  tft.setTextSize(2);
  tft.setTextColor(WHITE, BLACK);

  tft.setCursor(10, WEATHER_TEXT_Y1);
  tft.printf("%.1fC", temperature_array[0]);
  tft.setCursor(0, WEATHER_TEXT_Y2);
  tft.printf("%.2fmm", rain_array[0]);

  tft.setCursor(90, WEATHER_TEXT_Y1);
  tft.printf("%.1fC", temperature_array[1]);
  tft.setCursor(80, WEATHER_TEXT_Y2);
  tft.printf("%.2fmm", rain_array[1]);

  tft.setCursor(174, WEATHER_TEXT_Y1);
  tft.printf("%.1fC", temperature_array[2]);
  tft.setCursor(164, WEATHER_TEXT_Y2);
  tft.printf("%.2fmm", rain_array[2]);
}

void setWeatherEmotion(int weatherCode)
{
  switch (weatherCode)
  {
  case 0:
    eyes.setEmotion(MOOD_HAPPY_L, MOOD_HAPPY_R);
    break;
  case 1:
  case 2:
  case 3:
  case 71:
  case 72:
  case 73:
  case 74:
  case 75:
  case 76:
  case 77:
    eyes.setEmotion(MOOD_NEUTRAL_L, MOOD_NEUTRAL_R);
    break;

  case 45:
  case 46:
  case 47:
  case 48:
  case 51:
  case 52:
  case 53:
  case 54:
  case 55:
  case 56:
  case 57:
  case 61:
  case 62:
  case 63:
  case 64:
  case 65:
  case 66:
  case 67:
  case 80:
  case 81:
  case 82:
  case 85:
  case 86:
  case 95:
  case 96:
  case 97:
  case 98:
  case 99:
    eyes.setEmotion(MOOD_ANGRY_L, MOOD_ANGRY_R);
    break;

  default:
    eyes.setEmotion(MOOD_CONFUSED_L, MOOD_CONFUSED_R);
    break;
  }
}

void weathericons(void)
{
  tft.fillRect(0, 55, SCREEN_WIDTH, SCREEN_HEIGHT - 55, BLACK); // Clear the display area for weather icons

  // Draw weather icons based on weather codes,
  for (int i = 0; i < 3; i++)
  {
    // Serial.printf("Weather code for position %d: %d\n", i, weather_code_array[i]);
    if (i == 0)
      setWeatherEmotion(weather_code_array[0]);

    int x = i * 80 + 2;
    int y = 60;

    switch (weather_code_array[i])
    {
    case 0:
      eyes.setEmotion(MOOD_HAPPY_L, MOOD_HAPPY_R);

      if (is_day_array[i] == 1)
      {
        tft.drawRGBBitmap(x, y, epd_bitmap_Clear_day70x70, 70, 70);
      }
      else
      {
        tft.drawRGBBitmap(x, y, epd_bitmap_Clear_night70x70, 70, 70);
      }
      break;
    case 1:
    case 2:
      eyes.setEmotion(MOOD_NEUTRAL_L, MOOD_NEUTRAL_R);
      if (is_day_array[i] == 1)
      {
        tft.drawRGBBitmap(x, y, epd_bitmap_Partly_cloudy_day70x70, 70, 70);
      }
      else
      {
        tft.drawRGBBitmap(x, y, epd_bitmap_Mostly_clear_night70x70, 70, 70);
      }
      break;
    case 3:
      eyes.setEmotion(MOOD_NEUTRAL_L, MOOD_NEUTRAL_R);
      tft.drawRGBBitmap(x, y, epd_bitmap_Overcast70x70, 70, 70);
      break;
    case 45:
    case 46:
    case 47:
    case 48:
      eyes.setEmotion(MOOD_ANGRY_L, MOOD_ANGRY_R);
      tft.drawRGBBitmap(x, y, epd_bitmap_Overcast_fog70x70, 70, 70);
      break;
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
      eyes.setEmotion(MOOD_ANGRY_L, MOOD_ANGRY_R);
      tft.drawRGBBitmap(x, y, epd_bitmap_Overcast_drizzle70x70, 70, 70);
      break;
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
      eyes.setEmotion(MOOD_ANGRY_L, MOOD_ANGRY_R);
      tft.drawRGBBitmap(x, y, epd_bitmap_Umbrella70x70, 70, 70);
      break;
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
      eyes.setEmotion(MOOD_NEUTRAL_L, MOOD_NEUTRAL_R);
      tft.drawRGBBitmap(x, y, epd_bitmap_Overcast_snow70x70, 70, 70);
      break;
    case 80:
    case 81:
    case 82:
    case 85:
    case 86:
      eyes.setEmotion(MOOD_ANGRY_L, MOOD_ANGRY_R);
      tft.drawRGBBitmap(x, y, epd_bitmap_Umbrella70x70, 70, 70);
      break;
    case 95:
      eyes.setEmotion(MOOD_ANGRY_L, MOOD_ANGRY_R);
      tft.drawRGBBitmap(x, y, epd_bitmap_Thunderstorms70x70, 70, 70);
      break;
    case 96:
    case 97:
    case 98:
    case 99:
      eyes.setEmotion(MOOD_ANGRY_L, MOOD_ANGRY_R);
      tft.drawRGBBitmap(x, y, epd_bitmap_Thunderstorms_rain70x70, 70, 70);
      break;

    default:
      tft.fillRect(x, y, 70, 70, BLACK);
      eyes.setEmotion(MOOD_CONFUSED_L, MOOD_CONFUSED_R);
      tft.fillTriangle(x + 35, y + 25, x + 25, y + 45, x + 45, y + 45, RED);
      tft.drawLine(x + 10, y + 10, x + 60, y + 60, RED);
      tft.drawLine(x + 10, y + 60, x + 60, y + 10, RED);
      break;
    }
  }
}

void setup()
{
  version = VERSION;
  Serial.begin(115200); // debug interface
  Serial.print("\nNabby-tiny-blink is starting\n");

  tft.init(SCREEN_WIDTH, SCREEN_HEIGHT);
  tft.fillScreen(BLACK);
  tft.setRotation(2);
  tft.setTextSize(2);
  tft.setTextColor(GREEN, BLACK);
  tft.setCursor(50, 20);
  tft.printf("NABBY WEATHER\n");

  tft.drawBitmap(40, 50, nabbyBW180x297, 180, 297, WHITE); // Draw the Nabby image on the TFT display

  connectWifi(); // connect to WiFi access point
                 //  delay(2000);

  // Add the parser commands to the DynamicCommandParser
  dcp_ser.addParser("inf", getInfo);
  dcp_ser.addParser("hlp", printHelp);
  dcp_ser.addParser("mvp", multipleVariableParser);
  dcp_ser.addParser("mod", setMoodParser);
  dcp_ser.addParser("gwh", getWeatherData);
  dcp_ser.addParser("gbt", getBattery);
  printParserCommands();

  dcp_udp.addParser("inf", getInfo);
  dcp_udp.addParser("gbt", getBattery);

  // gpio_set_drive_capability(GPIO_NUM_22, GPIO_DRIVE_CAP_2); // Set GPIO22 drive capability to default (medium)
  //  gpio_set_drive_cOTA_0 and OTA_1, apability(GPIO_NUM_23, GPIO_DRIVE_CAP_2); // Set GPIO23 drive capability to default (medium)

  // pinMode(LED_BUILTIN, OUTPUT); // GPIO2 is connected to the on-board LED on the XIAO ESP32C6 board
  //  pinMode(21, OUTPUT);          // GPIO21 is connected to the external LED connected to the XIAO ESP32C6 board

  pinMode(A0, INPUT); // Configure A0 as ADC input for Battery measurement

  get_weather_data(); // get the weather data from the open-meteo API
  weathertext();
  weathericons();

  Serial.println("end of setup()");
}

char c;
float Vbattf = 0.0; // Battery voltage in volts
int barWidth = 0;   // Width of the battery bar based on voltage

void loop()
{
  static unsigned long lastChange = 0;
  static unsigned char toggle = 0;

  if (millis() - lastChange > 60000)
  {
    lastChange = millis();

    get_weather_data(); // get the weather data from the open-meteo API

    weathertext();
    weathericons();
    /* // ESP32C3 does not have built-in LED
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
          */
    uint32_t Vbatt = 0;
    for (int ii = 0; ii < 16; ii++)
    {
      Vbatt += analogReadMilliVolts(A0); // Read and accumulate ADC voltage
    }
    Vbattf = 2 * Vbatt / 16 / 1000.0; // Adjust for 1:2 divider and convert to volts

    barWidth = ((Vbattf - BATT_MIN) / (BATT_MAX - BATT_MIN)) * (SCREEN_WIDTH - 15); // Calculate the width of the battery bar based on voltage
    if (barWidth < 0)
      barWidth = 0;
    else if (barWidth > SCREEN_WIDTH - 15)
      barWidth = SCREEN_WIDTH - 15;

    tft.fillRect(5, BAR_POS - 1, SCREEN_WIDTH - 10, SCREEN_HEIGHT - BAR_POS, BLACK); // Clear the battery bar area

    if (barWidth < 50)
      tft.fillRect(5, BAR_POS - 1, barWidth, SCREEN_HEIGHT - BAR_POS, RED); // Draw the battery bar based on voltage
    else if (barWidth < 100)
      tft.fillRect(5, BAR_POS - 1, barWidth, SCREEN_HEIGHT - BAR_POS, ORANGE); // Draw the battery bar based on voltage
    else
      tft.fillRect(5, BAR_POS - 1, barWidth, SCREEN_HEIGHT - BAR_POS, GREEN); // Draw the battery bar based on voltage

    Serial.printf("Battery Voltage: %.3fV   %.0f%%\n", Vbattf, 100.0*barWidth/240.0); // Output voltage to 3 decimal places
  }

  eyes.renderEmotions(canvas); // Calculate physics AND pushes the Eyes to the physical screen

  while (Serial.available() > 0)
  {
    c = Serial.read();
    Serial.print(c);
    dcp_ser.appendChar(c);
  }
  handleUdp(); // handle and parse commands received via UDP
}
