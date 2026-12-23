// This file is part of Nabby-tiny.
// Nabby-tiny is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// Nabby-tiny is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
// You should have received a copy of the GNU General Public License along with Nabby-tiny. If not, see <https://www.gnu.org/licenses/>.

#include "WString.h"

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

String latitude = "52.437";
String longitude = "4.639";
String location = "Santpoort-noord, NL"; // Example: Santpoort-noord, NL

// Type the timezone you want to get the time for
String timezone = "Europe/Amsterdam";

// Store date and time
//String current_date_time;
//String current_date;
//String last_weather_update;
String temperature;
String humidity;
String is_day;
String weather_code;
String weather_description;

float temperature_array[4];
float humidity_array[4];
int weather_code_array[4];
int is_day_array[4];


// SET VARIABLE TO 0 FOR TEMPERATURE IN FAHRENHEIT DEGREES
#define TEMP_CELSIUS 1

#if TEMP_CELSIUS
String temperature_unit = "";
const char degree_symbol[] = "\u00B0C";
#else
String temperature_unit = "&temperature_unit=fahrenheit";
const char degree_symbol[] = "\u00B0F";
#endif

/*
  WMO Weather interpretation codes (WW)- Code	Description
  0	Clear sky
  1, 2, 3	Mainly clear, partly cloudy, and overcast
  45, 48	Fog and depositing rime fog
  51, 53, 55	Drizzle: Light, moderate, and dense intensity
  56, 57	Freezing Drizzle: Light and dense intensity
  61, 63, 65	Rain: Slight, moderate and heavy intensity
  66, 67	Freezing Rain: Light and heavy intensity
  71, 73, 75	Snow fall: Slight, moderate, and heavy intensity
  77	Snow grains
  80, 81, 82	Rain showers: Slight, moderate, and violent
  85, 86	Snow showers slight and heavy
  95 *	Thunderstorm: Slight or moderate


void get_weather_data()
{float temperature_array[4];
    if (WiFi.status() == WL_CONNECTED)
  96, 99 *	Thunderstorm with slight and heavy hail

0            -> clear
1..2         -> partly-cloudy
3            -> cloudy
45..48       -> fog
51..67       -> rain
71..86       -> snow
80..82       -> showers
95..99       -> thunderstorm

Clear
Partly cloudy
Cloudy
Fog


void get_weather_data()
{float temperature_array[4];
    if (WiFi.status() == WL_CONNECTED)
Drizzle
Rain
Snow
Showers
Snow showers
Thunderstorm
Thunderstorm hail

0 	Clear sky 	                        Clear        	☀️
1 	Mainly clear 	                    Partly Cloudy 	🌤️
2 	Partly cloudy 	                    Partly Cloudy 	⛅
3 	Overcast 	                        Cloudy       	☁️
45 	Fog 	                            Fog 	        🌫️
48 	Depositing rime fog                 Fog             🌫️
51 	Drizzle: Light intensity 	        Drizzle         🌦️
53 	Drizzle: Moderate intensity	        Drizzle         🌦️
55 	Drizzle: Dense intensity 	        Drizzle         🌧️
56 	Freezing drizzle: Light 	        Freezing Rain 	🌧️❄️
57 	Freezing drizzle: Dense 	        Freezing Rain 	🌧️❄️
61 	Rain: Slight intensity 	            Rain            🌧️
63 	Rain: Moderate intensity 	        Rain            🌧️
65 	Rain: Heavy intensity 	            Rain            🌧️
66 	Freezing rain: Light 	            Freezing Rain 	🌧️❄️
67 	Freezing rain: Heavy 	            Freezing Rain 	🌧️❄️
71 	Snow fall: Slight intensity         Snow            🌨️
73 	Snow fall: Moderate intensity       Snow            🌨️
75 	Snow fall: Heavy intensity 	        Snow            🌨️
77 	Snow grains 	                    Snow            🌨️
80 	Rain showers: Slight 	            Showers         🌦️
81 	Rain showers: Moderate 	            Showers         🌧️
82 	Rain showers: Violent 	            Showers         🌧️
85 	Snow showers: Slight 	            Snow Showers 	🌨️
86 	Snow showers: Heavy 	            Snow Showers 	🌨️
95 	Thunderstorm: Slight or moderate    Thunderstorm 	⛈️
96 	Thunderstorm with slight hail       Thunderstorm 	⛈️
99 	Thunderstorm with heavy hail        Thunderstorm


void get_weather_data()
{float temperature_array[4];
    if (WiFi.status() == WL_CONNECTED)
*/

void convertStr2FloatArray(const char *str, float *arr, size_t arrSize)
{
    //float value[4];
    int count = 0;
    char dest[100];

//    strcpy(dest, str);
    snprintf(dest, sizeof(dest), "%s", str);
    char *token = strtok(dest, "[],");

    while (token != NULL && count < arrSize)
    {
        arr[count++] = strtof(token, NULL);
        token = strtok(NULL, "[],");
    }
    printf("Converted Float Array:\n");
      for (int i = 0; i < 4; i++) {
        printf("%.1f\n", arr[i]);
    }
}

void convertStr2IntArray(const char *str, int *arr, size_t arrSize)
{
    int count = 0;
    char dest[100];

//    strcpy(dest, str);
    snprintf(dest, sizeof(dest), "%s", str);
    char *token = strtok(dest, "[],");

    while (token != NULL && count < arrSize)
    {
        arr[count++] = strtol(token, NULL, 10);
        token = strtok(NULL, "[],");
    }
}



void get_weather_data()
{float temperature_array[4];
    if (WiFi.status() == WL_CONNECTED)
    {
        HTTPClient http;
        // Construct the API endpoint
        /*
          String url = String("http://api.open-meteo.com/v1/forecast?latitude=" + latitude +
                              "&longitude=" + longitude +
                              "&current=temperature_2m,is_day,rain" +
                              "&hourly=temperature_2m,is_day,weather_code" +
                              "&minutely_15=rain,temperature_2m" +
                              temperature_unit +
                              "&timezone=" + timezone +
                              "&forecast_days=1");
  */
        // https://api.open-meteo.com/v1/forecast?latitude=52.437&longitude=4.639&hourly=temperature_2m,weather_code&current=temperature_2m,is_day,rain&timezone=Europe%2FBerlin&forecast_days=1
        // https://api.open-meteo.com/v1/forecast?latitude=52.4336&longitude=4.6422&forecast_days=1&hourly=&minutely_15=temperature_2m,relative_humidity_2m,rain,weather_code,is_day
float temperature_array[4];
        // https://api.open-meteo.com/v1/forecast?latitude=52.4336&longitude=4.6422&minutely_15=temperature_2m,relative_humidity_2m,rain,weather_code,is_day&forecast_minutely_15=4
        String url = String("http://api.open-meteo.com/v1/forecast?latitude=" + latitude +
                            "&longitude=" + longitude +
                            "&minutely_15=rain,temperature_2m" + ",relative_humidity_2m,rain,weather_code,is_day&forecast_minutely_15=4");
        http.begin(url);
        int httpCode = http.GET(); // Make the GET request

        if (httpCode > 0)
        {
            // Check for the response
            if (httpCode == HTTP_CODE_OK)
            {
                String payload = http.getString();
                Serial.printf("Weather Code: %d\n", weather_code);
                Serial.println("Request information :");
                // Serial.println(payload);

                // Parse the JSON to extract the time
                JsonDocument doc;
                DeserializationError error = deserializeJson(doc, payload);
                if (!error)
                {
                    // current_date_time = String(doc["current"]["time"]);
                    // Serial.printf("Current_Datetime: %s\n", current_date_time.c_str());
                    //  Split the datetime into date and time
                    // int splitIndex = current_date_time.indexOf('T');
                    // current_date = current_date_time.substring(0, splitIndex);
                    // last_weather_update = current_date_time.substring(splitIndex + 1, splitIndex + 9); // Extract time portion
                    // Serial.printf("Last Weather Update: %s %s\n", current_date.c_str(), last_weather_update.c_str());

                    temperature = String(doc["minutely_15"]["temperature_2m"]);
                    Serial.printf("Temperature: %s %s\n", temperature.c_str(), degree_symbol);
                    convertStr2FloatArray(temperature.c_str(), temperature_array, 4);

  printf("Converted Float Array after conversion:\n");
      for (int i = 0; i < 4; i++) {
        printf("%.1f\n", temperature_array[i]);
    }



                    humidity = String(doc["minutely_15"]["relative_humidity_2m"]);
                    Serial.printf("Humidity: %s %%\n", humidity.c_str());
                    convertStr2FloatArray(humidity.c_str(), humidity_array, 4);

                    weather_code = String(doc["minutely_15"]["weather_code"]);
                    Serial.printf("Weather Code: %s\n", weather_code.c_str());
                    convertStr2IntArray(weather_code.c_str(), weather_code_array, 4);

                    is_day = String(doc["minutely_15"]["is_day"]);
                    Serial.printf("Is Day: %s%%\n", is_day.c_str());
                    convertStr2IntArray(is_day.c_str(), is_day_array, 4);
                }
                else
                {
                    Serial.print("deserializeJson() failed: ");
                    Serial.println(error.c_str());
                }
            }
            else
            {
                Serial.println("Failed");
            }
        }
        else
        {
            Serial.printf("GET request failed, error: %s\n", http.errorToString(httpCode).c_str());
        }
        http.end(); // Close connection
    }
    else
    {
        Serial.println("Not connected to Wi-Fi");
    }
}


