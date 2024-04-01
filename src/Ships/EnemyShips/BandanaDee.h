#pragma once
#include "enemy.h"

class BandanaDee : public EnemyShip {

    public:
        BandanaDee(int xpos, int ypos);
        void update(const ofPoint& playerPos) override;
        void draw() override;
        void shoot() override;
};
