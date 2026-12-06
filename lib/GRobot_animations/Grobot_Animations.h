// This file is part of Nabby-tiny.
// Nabby-tiny is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// Nabby-tiny is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
// You should have received a copy of the GNU General Public License along with Nabby-tiny. If not, see <https://www.gnu.org/licenses/>.
//
// Animation_config.h is based on GRobot_Animations library originally created by Tanmay Wankar. https://github.com/tanmaywankar/Grobot_Animations.
// GRobot_Animations is licensed under the MIT License.  See the LICENSE file for details.
//

#ifndef GROBOT_ANIMATIONS_H
#define GROBOT_ANIMATIONS_H
#include "Moods.h"
#include "Animation_config.h"
// #include <Arduino.h>
#include <Adafruit_ST7789.h>

//eye state definitions for easy emotion switching

struct EyeState {
  float topH;
  float botH; 
  float tilt;  
  float pR;
  float eyeRadius;

  //velocities for spring motion

  float vTop;
  float vBot;
  float vTilt;
  float vPR;
  float veyeRadius;
};

class GrobotEyes{
    public:
        GrobotEyes(uint16_t eyeColor, uint16_t bgColor);
        void setEmotion(const MoodData& mood);
        void setEmotion(const MoodData& left, const MoodData& right);
        void renderEmotions(GFXcanvas1 &canvas); // void renderEmotions(TFT_eSprite &canvas);
        void HUD(Adafruit_ST7789 &canvas); // void HUD(TFT_eSPI &canvas);
        void updateDeltaTime();
        void blink();
        void lookAt(int x, int y);
    
    private:
        // //the state that we are currently in
        EyeState currentR, currentL;
        //the state that we are want to transition to
        EyeState targetL, targetR;
        //the base state of an emotion, so that blinking wont affect the angry eyes
        EyeState baseL, baseR;


        //eye definitons
        //light green color for grobot's inner eye 
        //it looks way different on my tft and pc so you might need to change it as per your needs
        uint16_t _eyeColor, _bgColor;
        float eyeRadius;
        int eyeGap;
        int eyeOffset;

        //eyelid definition
        unsigned long lastBlinkTime = 0;
        int blinkTime;
        int blinkDelay;

        //adding Delta Time so as to maintain fluidity no matter the fps
        unsigned long lastFrameTime = 0;
        float dT = 0;
        float currentFPS = 0;

        //canvas movement, for eyes
        float canvasX = 0, canvasY = 0;
        float targetCanvasX = 0, targetCanvasY = 0;
        float vCanvasX = 0, vCanvasY = 0;


        void setBase(EyeState &eye, float top, float bot, float tilt, float pR, float radius);
        void drawEye(GFXcanvas1 &canvas, int eX, int eY, int pR, int eyeRadius, int lidH, int botH, int tilt, bool isLeft); //void drawEye(TFT_eSprite &canvas, int eX, int eY, int pR, int eyeRadius, int lidH, int botH, int tilt, bool isLeft);
        void applySpring(float &current, float &velocity, float target, float dt, float stiffness= DEFAULT_STIFFNESS, float damping = DEFAULT_DAMPING);

};

#endif
