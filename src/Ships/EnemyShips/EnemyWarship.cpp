#include "EnemyWarship.h" // almost the same settings(code) as the other enemies (cruiser and vanguard)

EnemyWarship::EnemyWarship(int xpos, int ypos) : EnemyShip(xpos, ypos, 0.5, 10, 80){ //has slower speed
    amIBoss = false;
    enemyShipSprite.load("CompressedImages/newEnemy-min.png");
    enemyHitBox = new HitBox(pos, enemyShipSprite.getWidth() * 0.2, enemyShipSprite.getHeight() * 0.2);
}

void EnemyWarship::update(const ofPoint& playerPos) {
    // Calculate the angle to the player
        ofVec2f toPlayer = playerPos - pos;
        float angleToPlayer = ofRadToDeg(-atan2(toPlayer.x, toPlayer.y));

    // Update ship's orientation
        shipOrientation = angleToPlayer;

    // Move towards the player
        pos += toPlayer.getNormalized() * speed;
        enemyHitBox->box.setPosition(pos.x - 15, pos.y - 10);

    this->shotTimer++;
    // Check if the ship should shoot
        if (shotTimer % 200 == 0) {
            shoot();
            shotTimer = 0; // resets the timer
        }
        if (shotTimer % 180 == 0) {
            shoot();
            shotTimer = 0; 
        }
}


void EnemyWarship::draw() {
    ofPushMatrix();
    ofTranslate(pos.x, pos.y);
    ofRotateDeg(shipOrientation);
    enemyShipSprite.draw(-32, -32, 60, 60);
    ofPopMatrix();
    
    if(showHitboxes){
        enemyHitBox->draw();
    }
}


void EnemyWarship::shoot() {
    // Create a new projectile and add it to the list of bullets
        isEnemy = true;
        Projectiles p = Projectiles(pos, shipOrientation + 90);
        p.setColors(ofColor::red, ofColor::orange);
        enemyBullets.push_back(p);
        SoundManager::playSong("bulletSound", false);
}