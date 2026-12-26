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

// Preset Moods:  Topheight, Bottomheight, Tilt, PupilsSize, Eyesize) 
const MoodData MOOD_NEUTRAL_L     = {0, 0, 0, 15, 38};
const MoodData MOOD_NEUTRAL_R     = {0, 0, 0, 15, 38};

const MoodData MOOD_ANGRY_L      = {0, 13, 39, 20, 42}; // {0, 0, 37, 15, 40};
const MoodData MOOD_ANGRY_R      = {0, 13, 39, 20, 42}; // {0, 0, 37, 15, 40};

const MoodData MOOD_SAD_L         = {16, 25, -12, 15, 42}; // {0, 0, -37, 15, 40};
const MoodData MOOD_SAD_R         = {16, 25, -12, 15, 42}; // {0, 0, -37, 15, 40};

const MoodData MOOD_WINK_L       = {0, 35, 25, 15, 38};
const MoodData MOOD_WINK_R       = {0, 35, 25, 5, 20};

const MoodData MOOD_HAPPY_L      = {0, 40, 0, 15, 42};   //{0, 40, 0, 15, 40};
const MoodData MOOD_HAPPY_R      = {0, 40, 0, 15, 42};   //{0, 40, 0, 15, 40};

const MoodData MOOD_SUSPICIOUS_L  = {34, 28, 0, 15, 42};
const MoodData MOOD_SUSPICIOUS_R  = {34, 28, 0, 15, 42};

const MoodData MOOD_CONFUSED_L    = {0, 0, 0, 10, 38}; //{0, 0, 0, 15, 40}; // Placeholder for a confused mood
const MoodData MOOD_CONFUSED_R    = {0, 17, 0, 17, 38}; //{0, 0, 0, 15, 40}; // Placeholder for a confused mood

#endif
