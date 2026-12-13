// This file is part of Nabby-tiny.
// Nabby-tiny is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// Nabby-tiny is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
// You should have received a copy of the GNU General Public License along with Nabby-tiny. If not, see <https://www.gnu.org/licenses/>.
//
// Animation_config.h is based on GRobot_Animations library originally created by Tanmay Wankar. https://github.com/tanmaywankar/Grobot_Animations.
// GRobot_Animations is licensed under the MIT License.  See the LICENSE file for details.
//

#ifndef ANIMATION_CONFIG_H
#define ANIMATION_CONFIG_H

//change these values as per your device size and requirements
#define DEFAULT_EYE_RADIUS 40     // the mood will override this default. 
#define DEFAULT_PUPIL_RADIUS 15   // the mood will override this default. 
#define DEFAULT_EYE_GAP  15 // The actual gap will change depending on the default EYE_RADIUS  
//the height of the base canvas (use it to change the scaling up or down)
//default is 120.0
#define BASE_DESIGN_HEIGHT 160 // the higher the value, the smaller the eyes was 120

//your screen dimensions
#define PHYSICAL_SCREEN_HEIGHT 240.0
#define PHYSICAL_SCREEN_WIDTH 240.0

// Position the canvas will be rendered on the screen
#define CANVAS_POSITION_X 0
#define CANVAS_POSITION_Y 120

//if you want a rectangle border around the eyes, set this to true.  If false, no border will be drawn.
#define RECTANGLE_BORDER false

//animation Defaults
#define DEFAULT_STIFFNESS 180.0
#define DEFAULT_DAMPING 15.0
#define DEFAULT_BLINK_TIME 12000   //  every 12 seconds eyes will blink. Note the random values.
#define DEFAULT_BLINK_TIME_RANDOM 3000 // default value will be range between subtracted and added value to get the final blink time

#define DEFAULT_BLINK_DELAY 200 // 200 milliseconds for the eyelid to close and open. Note the random values.
#define DEFAULT_BLINK_DELAY_RANDOM 50  // default value will be range between subtracted and added value to get the final delay time

//for animating the actual canvas 
#define CANVAS_STIFFNESS 140.0
#define CANVAS_DAMPING  18.0

//interval between the moods change
//#define DEFAULT_MOOD_INTERVAL 10000 // This is used in case moodSwitch()is called for automatic moodswitching. 
#endif
