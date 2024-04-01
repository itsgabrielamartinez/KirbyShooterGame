#pragma once
#include "Enemy.h"


class WaddleDee : public EnemyShip {
    public:
        WaddleDee(int xpos, int ypos);

        void update(const ofPoint& playerPos) override;
        void draw() override;
        void shoot() override;

};