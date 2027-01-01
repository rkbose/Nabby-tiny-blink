// This file is part of Nabby-tiny.
// Nabby-tiny is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// Nabby-tiny is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
//

#ifndef WEATHER_h
#define WEATHER_h

void get_weather_data(); // get the weather data from the open-meteo API

extern float temperature_array[4];
extern float humidity_array[4];
extern float rain_array[4];
extern int weather_code_array[4];
extern int is_day_array[4];

extern String current_date_time;

extern const char degree_symbol[4];

#endif

/*
  WMO Weather interpretation codes (WW)- Code	Description
  0	Clear sky
  1, 2, 3	    Mainly clear, partly cloudy, and overcast
  45, 48	    Fog and depositing rime fog
  51, 53, 55	Drizzle: Light, moderate, and dense intensity
  56, 57	    Freezing Drizzle: Light and dense intensity
  61, 63, 65	Rain: Slight, moderate and heavy intensity
  66, 67	    Freezing Rain: Light and heavy intensity
  71, 73, 75	Snow fall: Slight, moderate, and heavy intensity
  77	        Snow grains
  80, 81, 82	Rain showers: Slight, moderate, and violent
  85, 86	    Snow showers slight and heavy
  95            Thunderstorm: Slight or moderate
  96, 99        Thunderstorm with slight and heavy hail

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
*/