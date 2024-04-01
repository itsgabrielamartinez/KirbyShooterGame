#include "Magolor.h"

Magolor::Magolor(int xpos, int ypos, string name) : Boss(xpos, ypos,0.5, 950, name) {
    enemyShipSprite.load("CompressedImages/Magolor.png");
    enemyHitBox = new HitBox(pos.x, pos.y, enemyShipSprite.getWidth() * 0.6, enemyShipSprite.getHeight() * 0.50);
    
    shootingPoint = ofPoint(pos.x, pos.y);
    
    pos.x = (ofGetWindowWidth() / 2) - 50;
    pos.y = (ofGetWindowHeight() / 2) - 50;


}
    
void Magolor::update(const ofPoint& playerPos) {
    // pos.x += speed;
    enemyHitBox->box.setPosition(pos.x, pos.y);   // Update the hitbox to follow the boss
    shootingPoint = ofPoint(pos.x + 55, pos.y + 50);   // Update the shooting point


    // Shoot bullets in a semi-circular motion
    if (shotTimer % 10  == 0) { // Adjust the value for the frequency of shooting
        shoot();
    }

    if(enemyBullets.size() > 0) {
        // Update bullets
        for (Projectiles& bullet : enemyBullets) {
            bullet.update();
        }
    }

    // Increment shot timer
    shotTimer++;

}

void Magolor::draw() {
    ofPushMatrix();
    //ofTranslate(pos.x, pos.y);
    // ofRotateDeg(shipOrientation);
    enemyShipSprite.draw(ofGetWindowWidth() / 2 - 100, ofGetWindowHeight() / 2 - 100, 200, 200);
    ofPopMatrix();
    
    // Uncomment this if you want to see the hitbox for the enemy
    if(showHitboxes){
        enemyHitBox->draw();
    }
    
    showBossHealth();
}


void Magolor::shoot() {
    const int numBullets = 2; // Increase the number of bullets for a smoother spiral
    //const float angleStep = 360.0 / numBullets; // Ensure a full circle is covered

    for (int i = 0; i < numBullets; ++i) {
        // Calculate the angle for each bullet, incorporating the shootAngleOffset
        float angle = i + shootAngleOffset;

        // Create and initialize the bullet at the boss's position with the given angle
        // Note: The angle is directly used in the Projectiles constructor
        Projectiles bullet(shootingPoint, angle, false);
        bullet.setSpeed(9);
        bullet.setColors(ofColor::red, ofColor::orange); // Set desired colors
        enemyBullets.push_back(bullet);
    }   

    // Increment the shootAngleOffset for the next call to shoot() to continue the spiral
    shootAngleOffset += 15.0; // Adjust this value for the desired spiral rotation speed

    // Optional: Reset shootAngleOffset to keep it within 0-360 degrees to avoid overflow
    if(shootAngleOffset >= 360.0) {
        shootAngleOffset -= 360.0;
    }
    SoundManager::setVolume("bulletSound", 0.7);
    SoundManager::playSong("bulletSound", false);
}