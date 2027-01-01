// This file is part of Nabby-tiny.
// Nabby-tiny is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// Nabby-tiny is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
//

#include <HardwareSerial.h>
#include "Parsers.h"
#include <AsyncUDP.h>

#include <Weather.h>

extern String version;

void printParserCommands(void)
{
  Serial.print("\n   ===> Commands:\n");
  Serial.print("      /inf      --- shows version\n");
  Serial.print("      /hlp      --- print commands\n");
  Serial.print("      /gwh      --- get weather data\n");
  Serial.print("      /gbt      --- get battery data\n");
  Serial.print("      /mod,m,d  --- Set mood temporarily(mood,day)\n");
  Serial.print("      /mvp,x,x  --- dummy command\n");
}

/**************************************************************************/
/*
   Parser for multiplevariable commands. This is a dummy and test command currently

    NOTE:
    - On serial stream will print xx
    - On UDP stream: will return xx
*/
/**************************************************************************/
String multipleVariableParser(char **values, int valueCount, bool udppackets)
{
  Serial.println("   ===> multipleVariableParser:");
  for (int i = 1; i < valueCount; i++)
  {
    Serial.print("  values[");
    Serial.print(i);
    Serial.print("]: ");
    Serial.print(values[i]);
    int jj;
    sscanf(values[i], "%d", &jj);
    Serial.printf(" the value is %d\n", jj);
  }
  return ("MVP is done   ");
}

/**************************************************************************/
/*
   Parser for setting temporarily the mood command.

    NOTE:
    - On serial stream set mood on display
    - On UDP stream: will set mood on display
*/
/**************************************************************************/
extern int weather_code_array[4];
extern int is_day_array[4];
extern void weathericons(void);

String setMoodParser(char **values, int valueCount, bool udppackets)
{
  Serial.println("   ===> setMoodParser:");

  int ii, jj;
  sscanf(values[1], "%d", &ii);
  sscanf(values[2], "%d", &jj);
  Serial.printf("valueCount = %d\n", valueCount);

  if (ii >= 0 && ii <= 99 && jj >= 0 && jj <= 1 && valueCount == 3)
  {
    weather_code_array[0] = ii;
    weather_code_array[1] = ii;
    weather_code_array[2] = ii;
    is_day_array[0] = jj;
    is_day_array[1] = jj;
    is_day_array[2] = jj;

    weathericons();
  }
  else
  {
    Serial.printf("Invalid mood or day value: %d, %d\n", ii, jj);
  }
  return ("MOD is done   ");
}

/**************************************************************************/
/*
    Parser for the getWeatherData command

    NOTE:
    - On serial stream will print the weather data: humidity and time stamps
    - On UDP stream: will return humidity data
*/
/**************************************************************************/
String getWeatherData(char **values, int valueCount, bool udppackets)
{
  char buffer[100];
  if (valueCount > 1)
    Serial.print("   ===> getWeatherData does not accept parameters.");
  else
  {
    if (!udppackets)
    {
      Serial.printf("\nHumidity: %.1f%%\n", humidity_array[0]);
      Serial.printf("Time: %s\n", current_date_time.c_str());
    }
  }
  snprintf(buffer, 100, "Humidity: {%.1f%%}  [GWH done]", humidity_array[0]);
  return (buffer);
}

/**************************************************************************/
/*
    Parser for the getBattery command

    NOTE:
    - On serial stream will print battery voltage and bar width
    - On UDP stream: will return battery voltage
*/
/**************************************************************************/
extern float Vbattf;
extern int barWidth;

String getBattery(char **values, int valueCount, bool udppackets)
{
  char buffer[100];
  if (valueCount > 1)
    Serial.print("   ===> getBattery does not accept parameters.");
  else
  {
    if (!udppackets)
    {
      Serial.printf("\nBattery Voltage: %.3f V\n", Vbattf);
      Serial.printf("Bar Width: %d\n", barWidth);
    }
  }
  snprintf(buffer, 100, "Battery Voltage: {%.3f V}  [GBT done]", Vbattf);
  return (buffer);
}

/**************************************************************************/
/*
    Parser for the getInfo command

    NOTE:
    - On serial stream will print the SW version
    - On UDP stream: will return SW version
*/
/**************************************************************************/
String getInfo(char **values, int valueCount, bool udppackets)
{
  char buffer[100];
  if (valueCount > 1)
    Serial.print("   ===> getInfo does not accept parameters.");
  else
  {
    if (!udppackets)
    {
      Serial.print("   ===> Software version Nabby-tiny: ");
      Serial.print(version);
    }
  }
  snprintf(buffer, 100, "Nabby-tiny Software version: {%s}   [INF done]", version.c_str());
  return (buffer);
}

// Parser printing help on commands
String printHelp(char **values, int valuecount, bool udppackets)
{
  printParserCommands();
  return ("HLP is done    ");
}
