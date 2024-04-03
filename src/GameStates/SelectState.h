#pragma once

#include "State.h"
#include "ofMain.h"

class CharSelect : public State{
    private:
        ofImage titleImage;
        ofImage ship; // so we can display the selected sprite
        vector<Button*> buttons;
        ofTrueTypeFont titleFont;
        ofTrueTypeFont textFont;
        
    public:
        CharSelect();
        void update();
        void draw();
        void reset();
        void keyPressed(int key);
        void keyReleased(int key);
        void mousePressed(int x, int y, int button);
        int count = 0;

};