#include "playerShip.h"
#include "ofApp.h"

//Parametrized Constructor for the playerShip
Player::Player(int Xposition, int Yposition){
    pos.x = Xposition;
    pos.y = Yposition;
    health = 100;
    shield = 0;
    ability = 100;
    velocity.set(0, 0);
    this->forceShield.load("CompressedImages/ForceShield.png");
    this->abilitySprite.load("ShipModels/KirbyAbility.png"); // for when the player uses ability

    this->shipOrientation = 0;
    accelerationAmount = 5.0; // Adjust the value as needed
    score = 0;
    hitBox =  HitBox(pos+ 10, 190 * 0.25, 200 * 0.25);
    damage = 10;
    upgraded = 1; // if 1 regular ship, if 2 upgraded player
    lastShotTime = 0;
    shotCooldown = 0.1;  // Set the cooldown duration to 0.5 seconds (adjust as needed)

}

Player::Player(){
    Player(ofGetWidth()/2, ofGetHeight()/2);
}

int Player::getScore() { return score; }
void Player::setScore(int score) { this->score = score; }

void Player::draw() {
        // Draw the ship sprite with the calculated rotation
            ofPushMatrix();
            ofTranslate(this->pos.x, this->pos.y);
            ofRotateDeg(shipOrientation);

            if (ForceShieldOn){
                this->forceShield.draw(-40, -40, 84, 84);
            }

            // temporarily disables the player sprite for the ability sprite
            if(this->usingAbility){
                this->abilitySprite.draw(-60, -60, 120, 120);
            } else { 
                this->shipSprite.draw(-35, -35, 70, 70);} // size from 45 -> 70
                                //  ^    ^  changed from -20 to -35 to fix offset
            ofPopMatrix();

            if (hasBomb){
                this->bombImage.draw(ofGetWidth() - 150, 30, 75, 75);
            }
                
        // Draw the hitbox around the player ship. Uncomment this line for testing purposes
            if(showHitbox)  this->hitBox.draw();
            
}   

void Player::update() {
    setSprite(ofApp::SelectedPlayerSprite);

    processPressedKeys();  //  the pressed keys and calculate orientation change

    velocity.limit(maxSpeed); // Limit the velocity to the maximum speed. Limit es ya una funcion de open frameworks
            
    pos += velocity; // Update position based on velocity
    this->hitBox.box.setPosition(pos.x - 15, pos.y - 15);
            
    velocity *= damping; // Apply damping to slow down the ship

    draw();  // Draw the ship

    if (ForceShieldOn == true){
        shield = shield - 0.3;
        if (shield <= 0){ //Force Shield se acab
            ForceShieldOn = false;  
        }
    }
    //Ability hanlding to rotate the player around
    if (usingAbility){
        timer+=1;
        if(timer < 65){
            shipOrientation+=10;
        } else {
            shipOrientation+=16;
        }
        if (timer % 140 == 0){ // when timer 140 stop
            usingAbility = false;
            timer = 0;
            SoundManager::playSong("KirbyShoot", false);
            SoundManager::setVolume("KirbyShoot", 200);
            for (int angle = 0; angle < 360; angle += 10) {
            Projectiles spitOut = Projectiles(ofPoint(this->pos.x, this->pos.y), angle, damage, upgraded);
            this->bullets.push_back(spitOut);
            this->ability = 0;
            }
        }
    }

    // Slowly fills ability bar over time
    if(this->ability < 100){
        this->ability = this->ability + 0.03;
    } 
}

void Player::shoot() { 
    // Calculate the current time
    float currentTime = ofGetElapsedTimef();

    // Check if enough time has passed since the last shot
        if (currentTime - lastShotTime >= shotCooldown) {
                Projectiles p = Projectiles(ofPoint(this->pos.x, this->pos.y), this->shipOrientation, damage, upgraded);
                p.setColors(ofColor::azure, ofColor::blueViolet);
                this->bullets.push_back(p);

            SoundManager::playSong("Beam", false);

            // Update the last shot time to the current time
            lastShotTime = currentTime;
        }
}

void Player::setShotCooldown(float shotCooldown) { this->shotCooldown = shotCooldown; }

void Player::removeMarkedBullets(){
    bullets.erase(remove_if(bullets.begin(), bullets.end(),
                        [](const Projectiles& p) { return p.markedForDeletion; }),
    bullets.end());
}

void Player::addPressedKey(int key) {
    key = tolower(key);

    keyMap[key] = true;
    isMoving = true; // Set the movement flag
}

void Player::processPressedKeys() {
    if(keyMap['w']) movement('w');
    if(keyMap['s']) movement('s');
    if(keyMap['d']) movement('d');
    if(keyMap['a']) movement('a');

    if(keyMap['q']) movement('q'); //shield
    if(keyMap['e']) DeployBomb();
    if(keyMap['r']) movement('r'); // ability

    if(keyMap[OF_KEY_SHIFT]) movement(OF_KEY_SHIFT); //sprint

    if(keyMap[' '] && !usingAbility) shoot();

            
    if (!isMoving) {
        // Apply damping to gradually slow down the ship when no keys are being pressed
        velocity *= damping; 
    }
}      

void Player::removePressedKey(int key) {
    key = tolower(key);
    keyMap[key] = false;
    if (key == OF_KEY_SHIFT){
        maxSpeed = 5; //When shift is unpressed, return to normal speed
    }
}

void Player::movement(char keyPressed) {
    ofVec2f acceleration;
    if (keyPressed == OF_KEY_SHIFT){
        maxSpeed = 10; // Es el doble del maxSpeed que es 5. 
    }

    if (keyPressed == 'w' && !usingAbility) {
        // Apply acceleration in the direction of the ship's orientation
        acceleration.set(cos(ofDegToRad(shipOrientation)) * accelerationAmount, sin(ofDegToRad(shipOrientation)) * accelerationAmount);
        }
    if (keyPressed == 's' && !usingAbility) {
        // Apply acceleration in the opposite direction of the ship's orientation
        acceleration.set(-cos(ofDegToRad(shipOrientation)) * accelerationAmount, -sin(ofDegToRad(shipOrientation)) * accelerationAmount);
        }

    // Apply force to velocity
    velocity += acceleration;
        
    if (keyPressed == 'a' && !usingAbility) {
        // Rotate the ship counterclockwise
        shipOrientation -= rotationSpeed;
        }
    if (keyPressed == 'd' && !usingAbility) {
        // Rotate the ship clockwise
        shipOrientation += rotationSpeed;
        }

    if (keyPressed == 'q' && shield == 100){
        ForceShieldOn = true;
    }
    if (keyPressed == 'r' && ability >= 100){
         UseAbility();
    }

}

void Player::BossDefeat(){
    this->bombImage.load("CompressedImages/Bomb-min.png");
    hasBomb = true;
    this->damage = 25; // increases player damage
    this->upgraded = 2; // changes player profile to upgraded
    SoundManager::playSong("Upgrade", false);
}

void Player::DeployBomb(){
     if (this->hasBomb){
        SoundManager::playSong("Boom", false);
        this->bombedEnemy = true; //kills enemies
        this->bombedBoss = true; //damages boss
        this->hasBomb = false;   // player no longer has a bomb
    }
}

void Player::UseAbility(){
        usingAbility = true;
        SoundManager::playSong("KirbyAbility", false);

        // Kirby in the middle (Not Recommended Since it kills you when last boss spawns)
        /* pos.x = ofGetWindowWidth()/2;
        pos.y = ofGetWindowHeight()/2;*/
}

// Logic to change the ship sprite accordingly
void Player::setSprite(int theSprite) {
    
    // Not Upgraded
    if(theSprite == 0){
        this->shipSprite.load("ShipModels/KirbyShip.png");
    }
    else if(theSprite == 1){
        this->shipSprite.load("ShipModels/KirbyLink.png");
    }
    else if(theSprite == 2){
        this->shipSprite.load("ShipModels/KirbyCrown.png");
    }
    else if(theSprite == 3){
        this->shipSprite.load("ShipModels/KirbyYellow.png");
    }
    
    // Upgraded
    if(this->upgraded == 2){
        if(theSprite == 0){
            this->shipSprite.load("ShipModels/KirbyShipUp.png");
        }
        else if(theSprite == 1){
            this->shipSprite.load("ShipModels/KirbyLinkUpgraded.png");
        }
        else if(theSprite == 2){
        this->shipSprite.load("ShipModels/KirbyCrownUp.png");
        }
        else if(theSprite == 3){
            this->shipSprite.load("ShipModels/KirbyYellowUp.png");
        }
    }
}