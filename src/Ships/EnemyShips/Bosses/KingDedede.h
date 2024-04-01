#pragma once
#include "Boss.h"


class Dedede : public Boss {
    private:
        float shootAngleOffset = 0.0; // Keep track of the shooting angle offset for the spiral pattern
        ofPoint shootingPoint;

        vector<ofPoint> possiblePositions;
        int switchPosIndex;
        int switchPosTimer;

    public:
        Dedede(int xpos, int ypos, string name);
        void update(const ofPoint& playerPos) override;
        void draw() override;
        void shoot() override;

};
