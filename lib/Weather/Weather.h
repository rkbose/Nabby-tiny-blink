// This file is part of Nabby-tiny.
// Nabby-tiny is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// Nabby-tiny is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
// You should have received a copy of the GNU General Public License along with Nabby-tiny. If not, see <https://www.gnu.org/licenses/>.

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
