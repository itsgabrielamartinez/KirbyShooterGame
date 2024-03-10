#pragma once

#include "enemy.h"

class EnemyWarship : public EnemyShip {

    public:
        EnemyWarship(int xpos, int ypos);
        void update(const ofPoint& playerPos) override;
        void draw() override;
        void shoot() override;
};