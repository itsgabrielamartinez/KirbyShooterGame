#include "Projectile.h"

Projectiles::Projectiles(ofPoint p, float angle, bool isPlayer) {
    this->position = p;                               // ^ check if projectiles are from player
    this->angle = angle;
    width = 7;
    height = 12;
    speed = 10;
    damage = 10;
    markedForDeletion = false;
    shooter = isPlayer; // bool for checking it the bullets are for the player
    // SHOOTER is defined so it can be used on the update() and draw() functions
    img.load("Other/Star.png");
}

Projectiles::Projectiles(ofPoint p, float angle, int dmg, bool isPlayer) {
    this->position = p;                                     // ^ check if projectiles are from player
    this->angle = angle;
    width = 7;
    height = 12;
    speed = 10;
    damage = dmg;
    markedForDeletion = false;
    shooter = isPlayer; // bool for checking it the bulletsa are for the player
    // SHOOTER is defined so it can be used on the update() and draw() functions
    img.load("Other/Star.png");

}

void Projectiles::update() {    
    // Calculate the new position based on angle and speed
    float vx = cos(ofDegToRad(angle)) * speed;
    float vy = sin(ofDegToRad(angle)) * speed;
    position.x += vx;
    position.y += vy;

    if(shooter){ // updates the STAR if the bullets are the player's
        img.draw(-img.getWidth() / 2, -img.getHeight() / 2);
    }
}

void Projectiles::draw(){
    ofPushMatrix();
    ofTranslate(position);
    ofRotateDeg(angle + 90); // Rotate the projectile based on its angle + 90 degrees to rotate in the appropriate orientation
    
    if(shooter) // draws the STAR if the bullets are the player's
    {
        img.draw(-img.getWidth() / 2, -img.getHeight() / 2);
    } else {
        // Draw the two ellipses with distinct colors
        ofSetColor(color1); //This color is for the tail of the projectile
        ofDrawEllipse(0, 0, width, height);
        ofSetColor(color2); //This color is the main color of the projectile
        ofDrawEllipse(0, -height / 2, width, height);
        ofSetColor(ofColor::white);
    }
        
    ofPopMatrix();
}

bool Projectiles::bulletIsOutOfBounds() {
    if (position.x < 0 || position.x > ofGetWidth() || position.y < 0 || position.y > ofGetHeight()) {
        return true; // Bullet is out of bounds
    }
    return false; // Bullet is within bounds
}

void Projectiles::markForDeletion() {
    markedForDeletion = true;
}

void Projectiles::setColors(ofColor c1, ofColor c2) {
    color1 = c1;
    color2 = c2;
}
