// This file is part of Nabby-tiny.
// Nabby-tiny is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// Nabby-tiny is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
// You should have received a copy of the GNU General Public License along with Nabby-tiny. If not, see <https://www.gnu.org/licenses/>.
//
// Animation_config.h is based on GRobot_Animations library originally created by Tanmay Wankar. https://github.com/tanmaywankar/Grobot_Animations.
// GRobot_Animations is licensed under the MIT License.  See the LICENSE file for details.
//

#ifndef MOODS_H
#define MOODS_H

struct MoodData {
    float topH;
    float botH;
    float tilt;
    float pR;
    float radius;
};

// Preset Moods - You can add more here 
const MoodData MOOD_NEUTRAL     = {0, 0, 0, 15, 40};
const MoodData MOOD_ANGRY       = {0, 0, 37, 15, 40};
const MoodData MOOD_SAD         = {0, 0, -37, 15, 40};

const MoodData MOOD_WINK        = {0, 35, 25, 0, 40};
const MoodData MOOD_HAPPY       = {0, 40, 0, 15, 40};

#endif
