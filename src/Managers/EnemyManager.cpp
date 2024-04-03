#include "EnemyManager.h"

// Define static members here

    //Boss related:
    vector<unique_ptr<Boss>> EnemyManager::bossList;
    bool EnemyManager::bossIsSpawning = false;
    bool EnemyManager::bossIsActive = false;

    bool EnemyManager::metaKnightSeen = false;
    bool EnemyManager::dededeSeen = false;
    bool EnemyManager::magolorSeen = false;

    string EnemyManager::whichBoss = "";
    int EnemyManager::bossWarningTimer = 0;

    bool EnemyManager::toggleHitBoxes = false;
    vector<unique_ptr<EnemyShip>> EnemyManager::enemyList;
    vector<unique_ptr<EnemyShip>> EnemyManager::enemiesForDeletion;
    int EnemyManager::enemySpawnTimer = 0;
    int EnemyManager::pointsPerUpdateCycle = 100 + 14 * 30;
    int EnemyManager::killSpreeTimer = 0;


// ================= Main Logic ====================
void EnemyManager::updateEnemies(Player* player){
    // Update timers and points for the current cycle
    decrementKillSpreeTimer();
    pointsPerUpdateCycle = 0;
    enemySpawnTimer++;

    if (bossWarningTimer > 0) {
       decrementBossWarningTimer(); // reduce the boss warning timer

        if(bossWarningTimer <= 0 && bossIsSpawning) {
            // Time to spawn the boss
            spawnBoss(whichBoss); // This actually spawns the boss in the world
        }
    }

    // Handle enemy spawning logic
    spawnEnemy(player);

    // Update each enemy's state and manage collisions
    for (auto& enemy : enemyList) {
        enemy->update(player->pos);
        updateEnemyBullets(enemy.get());
    }

    for(auto& Boss : bossList){
        Boss->update(player->pos);
        updateEnemyBullets(Boss.get());
    }

    // Check and handle collisions
    manageCollisions(player);

    // Remove enemies that have been marked for deletion
    removeEnemies();

}


void EnemyManager::manageCollisions(Player* player) {

  // Handle collisions between player bullets and enemies
    for (auto& enemy : enemyList) {
        enemy->showHitboxes = toggleHitBoxes;
        if (player->bombedEnemy){   //kills enemies instantly 
            enemy->takeDamage(25);
            if (enemy->isDead()) {
                    SoundManager::playSong("shipDestroyed", false);
                }
        }
        // Ability handler
        if (player->usingAbility){
            enemy->setSpeed(10); // enemies are attracted to the player faster
            if(enemy->getHitBox()->box.inside(player->pos.x, player->pos.y)){
                enemy->takeDamage(100); // enemies instantly die when in our hitbox area
                player->health = min(player->health + 5.0, 100.0); // Reward the player by healing them
                // Dead enemy handler
                if (enemy->isDead()) { 
                    SoundManager::playSong("shipDestroyed", false);
                    pointsPerUpdateCycle += enemy->getPoints();
                    resetKillSpreeTimer(150);
                }
            }
        }

        for (auto& bullet : player->bullets) {
            if (!bullet.bulletIsOutOfBounds() && enemy->getHitBox()->isHit(bullet)) {
                player->health = min(player->health + 3.0, 100.0); // Reward the player by healing them
                if (player->ForceShieldOn == false){ //si no tiene el shield
                    player->shield = min(player->shield + 3.0, 100.0); //Fills the bar up to 100 for each player bullet collision
                }

                enemy->takeDamage(bullet.getDamage());            // Enemy will take damage from the bullet
                if (enemy->isDead()) {
                    SoundManager::playSong("shipDestroyed", false);
                    pointsPerUpdateCycle += enemy->getPoints();
                    resetKillSpreeTimer(150);
                }
                bullet.markForDeletion(); // Mark bullet for deletion
            }
        }

        if(!player->ForceShieldOn && !player->usingAbility){
            if(enemy->getHitBox()->box.inside(player->pos.x, player->pos.y)){
                player->health = max(player->health - 0.75, 0.0); // Player loses health if enemy hits them
                }                     
        }
                                                      
    }
    if (enemyList.size() == 0 && player->bombedEnemy){ //If all enemies are killed, de-activate bomb
        player->bombedEnemy = false;
    }

    enemyList.erase(remove_if(enemyList.begin(), enemyList.end(), [](const unique_ptr<EnemyShip>& enemy){ return !enemy; }), enemyList.end());

    // Handle collisions between enemy bullets and the player
    for (auto& enemy : enemyList) {
        for (auto& bullet : enemy->getBullets()) {
            if (!bullet.bulletIsOutOfBounds() && player->hitBox.isHit(bullet) && !player->usingAbility) {
                if (player->ForceShieldOn == false){ //if player does not have shield
                    player->health = max(player->health - 10.0, 0.0);       // Player takes damage 
                }
                
                bullet.markForDeletion(); // Mark bullet for deletion (without it you would have a memory leak (Ask Bienve what are memory leaks))
            }
        }
    }

    for (auto& Boss : bossList) {
        Boss->showHitboxes = toggleHitBoxes;
        if (player->bombedBoss){   //boss takes damage for the bomb
            Boss->takeDamage(70);
            player->bombedBoss = false;
            if (Boss->isDead()) {                 
                    SoundManager::stopSong(whichBoss);
                    SoundManager::playSong("battle", false);
                    bossHasDied();
                    SoundManager::playSong("shipDestroyed", false);
                    pointsPerUpdateCycle += Boss->getPoints();
                    resetKillSpreeTimer(150);

                    player->BossDefeat();
                }
        }


        for (auto& bullet : player->bullets) {
            
            if (!bullet.bulletIsOutOfBounds() && Boss->getHitBox()->isHit(bullet)) {
                player->health = min(player->health + 3.0, 100.0); // Reward the player
                Boss->takeDamage(bullet.getDamage());
                
                if (Boss->isDead()) {                   //If the boss has died from a bullet
                    SoundManager::stopSong(whichBoss);
                    SoundManager::playSong("battle", false);
                    bossHasDied();
                    SoundManager::playSong("shipDestroyed", false);
                    pointsPerUpdateCycle += Boss->getPoints();
                    resetKillSpreeTimer(150);

                    player->BossDefeat();
                }

                bullet.markForDeletion(); // Mark bullet for deletion
            }
        }
        if(!player->ForceShieldOn && !player->usingAbility){
            if(Boss->getHitBox()->box.inside(player->pos.x, player->pos.y)){
                player->health = max(player->health - 3.0, 0.0); // Player loses health if 
                }                                               // they're inside the enemy hitBox
        }   
    }

    for (auto& Boss : bossList) {
        for (auto& bullet : Boss->getBullets()) {
            if (!bullet.bulletIsOutOfBounds() && player->hitBox.isHit(bullet)) {
                if (player->ForceShieldOn == false){ //if player does not have shield
                    player->health = max(player->health - 2.0, 0.0);       // Player takes damage 
                }
                bullet.markForDeletion(); // Mark bullet for deletion
            }
        }
    }

    // Clean up bullets marked for deletion in both player and enemies
    player->removeMarkedBullets();
    
    for (auto& enemy : enemyList) {
        enemy->removeMarkedBullets();
    }

}



void EnemyManager::updateEnemyBullets(EnemyShip* enemy){
    for (unsigned int i = 0; i < enemy->getBullets().size(); i++) {
       enemy->getBullets()[i].update();

    }
}

//  =================== Utility Method ====================
 ofVec2f EnemyManager::getRandomEdgePoint() {
    int edge = ofRandom(4);  // Select a random edge (0: top, 1: right, 2: bottom, 3: left)
    float x, y;

    if (edge == 0) {  // Top edge
        x = ofRandomWidth();
        y = 0;
    } else if (edge == 1) {  // Right edge
        x = ofGetWidth();
        y = ofRandomHeight();
    } else if (edge == 2) {  // Bottom edge
        x = ofRandomWidth();
        y = ofGetHeight();
    } else {  // Left edge
        x = 0;
        y = ofRandomHeight();
    }

    return ofVec2f(x, y);

}



// ==================== Timers and Reset ====================
void EnemyManager::decrementKillSpreeTimer() {
    if (killSpreeTimer > 0) {
        --killSpreeTimer;
    
    }
}

void EnemyManager::decrementBossWarningTimer() {
    if (bossWarningTimer > 0) {
        --bossWarningTimer;
    
    }
}

int EnemyManager::getKillSpreeTimer() {
    return killSpreeTimer;
}

int EnemyManager::getBossWarningTimer() {
    return bossWarningTimer;
}

void EnemyManager::resetKillSpreeTimer(int value) {
    killSpreeTimer = value;
}

void EnemyManager::resetBossWarningTimer(int value) {
    bossWarningTimer = value;
}


// ==================== Drawing ====================
void EnemyManager::drawEnemies() {
    for (const auto& enemy : enemyList) {
        enemy->draw();
        drawEnemyBullets(*enemy);
    }
    for (const auto& boss : bossList) {
        boss->draw();
        drawEnemyBullets(*boss);
    }
}

void EnemyManager::drawEnemyBullets(EnemyShip& enemy) {
    for (Projectiles& bullet : enemy.getBullets()) {
        bullet.draw();
    }
}

// ==================== Spawning Logic ====================
void EnemyManager::spawnEnemy(Player* player){
    int currentScore = player->getScore();
    int spawnInterval = whichSpawnInterval(currentScore);
    
    if (enemySpawnTimer >= spawnInterval) {
        ofPoint spawnLocation = getRandomEdgePoint();

        // Check if it's time to spawn a boss
        if (!bossIsActive) { // Ensure no boss is currently active before spawning another
            if (currentScore > 75000 && !magolorSeen && dededeSeen && metaKnightSeen) {
                //Spawn magolor
                initiateBossSpawn("Magolor"); // string se pasa a whichboss
                magolorSeen = true; 
            }
            else if (currentScore > 50000 && !dededeSeen && metaKnightSeen) {
                // Spawn King Dedede
                initiateBossSpawn("King Dedede");
                dededeSeen = true; // Prevent multiple spawns
            }
            else if (currentScore > 10000 && !metaKnightSeen){
                // Spawn MetaKnight
                initiateBossSpawn("Meta Knight");
                metaKnightSeen = true; // Prevent multiple spawns
            }
        }

        // Spawn regular enemies if no boss is being spawned
        if (currentScore > 5000) {
            enemyList.push_back(make_unique<EnemyWarship>(spawnLocation.x, spawnLocation.y));
        } 
        if (currentScore > 1500) { 
            enemyList.push_back(make_unique<BandanaDee>(spawnLocation.x, spawnLocation.y));
        }
        if(currentScore >= 0) {
            enemyList.push_back(make_unique<WaddleDee>(spawnLocation.x, spawnLocation.y));
        }
        enemySpawnTimer = 0; // Reset timer after spawning
    }
    
    }

bool EnemyManager::isBossSpawning() {
    return bossIsSpawning && bossWarningTimer > 0;
}

void EnemyManager::updateBossWarningTimer(float deltaTime) {
    if (bossWarningTimer > 0) {
        bossWarningTimer -= deltaTime;
    }
}

string EnemyManager::getSpawningBossType() {
    return EnemyManager::whichBoss;
}

void EnemyManager::initiateBossSpawn(string bossType) {
    bossIsActive = true;
    bossIsSpawning = true;
    whichBoss = bossType;
    SoundManager::playSong(bossType, true);
    resetBossWarningTimer(200); // Set to desired warning duration in frames per second (60fps = 1sec)
}


void EnemyManager::spawnBoss(const string& bossType) {
    // Based on bossType, spawn the actual boss
    if (bossType == "King Dedede") {
        dededeSeen = true;   
        auto boss = make_unique<Dedede>(0, ofGetHeight()/2 -50, "King Dedede");
        bossList.push_back(move(boss));
    } 
    else if (bossType == "Meta Knight") {
        metaKnightSeen = true;
        auto boss = make_unique<MetaKnight>(ofGetWidth()/2, 20, "Meta Knight");
        bossList.push_back(move(boss));
    }
    else if (bossType == "Magolor") {
        magolorSeen = true;
        auto boss = make_unique<Magolor>(ofGetWidth()/2, ofGetHeight()/2, "Magalor");
        bossList.push_back(move(boss));
    }
    // Reset the spawn timer and clear boss spawning flags
    enemySpawnTimer = 0;
    bossIsSpawning = false;
}


void EnemyManager::bossHasDied() {
    bossIsActive = false;
    bossIsSpawning = false;
    whichBoss = "";
}

int EnemyManager::whichSpawnInterval(int playerScore) {
    // Simplified example, adjust intervals as needed
    if (playerScore < 5000) return 50; // Decrease spawn interval for low scores
    if (playerScore < 1000) return 70; // Moderate spawn interval for medium scores
    if (!bossIsActive && dededeSeen) return 100; 
    if (!bossIsActive && metaKnightSeen) return 130; 
    if (!bossIsActive && magolorSeen) return 160;;
    if (bossIsActive) return 200; // Increase spawn interval when a boss is active
 
    return 250; // Default spawn interval for high scores or when a boss is likely
}

void EnemyManager::cleanUp() {
    enemyList.clear();
    bossList.clear();
    metaKnightSeen = false;
    dededeSeen = false;
    magolorSeen = false;
    bossHasDied();
}


void EnemyManager::removeEnemies() {
    enemyList.erase(remove_if(enemyList.begin(), enemyList.end(),
        [](const unique_ptr<EnemyShip>& enemy) { return enemy->isDead(); }),
        enemyList.end());

    bossList.erase(remove_if(bossList.begin(), bossList.end(),
        [](const unique_ptr<Boss>& boss) { return boss->isDead(); }),
        bossList.end());
}

