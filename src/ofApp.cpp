#include "ofApp.h"

// Global Variable for Sprites
int ofApp::SelectedPlayerSprite = 0;
//--------------------------------------------------------------
void ofApp::setup(){
    ofSetFrameRate(60); // Set frame rate for a smoother experience


    // ofSetEscapeQuitsApp(false);// Set 'ESC' key to not quit the app

    /*
        Sound Manager Setup:
        To add songs to the game, add them to the bin/data/Sounds folder and 
        add the name of the song and the path to it using the SoundManager::loadSong function as shown below.
    */

    SoundManager::loadSong("intro", "Sounds/MenuTheme.mp3");
    SoundManager::loadSong("battle", "Sounds/BattleTheme.mp3");
    SoundManager::loadSong("shipDestroyed", "Sounds/shipExplosion.wav");
    SoundManager::loadSong("Meta Knight", "Sounds/MetaKnightTheme.mp3");
    SoundManager::loadSong("King Dedede", "Sounds/KingDededeTheme.mp3");
    SoundManager::loadSong("Magolor", "Sounds/MagolorTheme.mp3");
    SoundManager::loadSong("button", "Sounds/buttonInteract.mp3");
    SoundManager::loadSong("bulletSound", "Sounds/shootingSound.mp3");
    SoundManager::loadSong("Beam", "Sounds/Laser_Beam.mp3");
    SoundManager::loadSong("KirbyAbility", "Sounds/KirbyInhale.mp3"); // sound Kirby makes when using ability
    SoundManager::loadSong("KirbyShoot", "Sounds/KirbyAbility.mp3"); // sound Kirby makes when finishing ability
    SoundManager::loadSong("KirbyDie", "Sounds/KirbyLoss.mp3");
    SoundManager::loadSong("ChooseMenu", "Sounds/CharMenu.mp3");
    SoundManager::loadSong("Boom", "Sounds/BombSound.wav");
    SoundManager::loadSong("Upgrade", "Sounds/playerUp.wav");
//States
    intro = new IntroState();
    battle = new ShipBattle();
    gameOver = new GameOverState();
    selectCharacter = new CharSelect(); // character selection state
    
    battle->displayBossWarning = false; // Setting the boss warning to false at the start to avoid a visual bug.
    
    currentState = intro; // Setting the starting state
    SoundManager::playSong("intro", false);

    //Volumes
    SoundManager::setVolume("intro", 0.5);
    SoundManager::setVolume("shipDestroyed", 0.7);
    ofSetLogLevel(OF_LOG_VERBOSE);

    Projectiles::setup(); // To load the projectiles images only once to avoid lag
}

//--------------------------------------------------------------

void ofApp::update(){
    currentState->update();

    // State switching
    if(currentState->hasFinished()){
        if(currentState->getNextState() == "IntroState") {
            SoundManager::playSong("intro", true);
            SoundManager::setVolume("intro", 0.7);
            EnemyManager::cleanUp(); //elimina los enemies para que no aparezcan cuando el jugador respawns
            battle= new ShipBattle(); //creates a new player each time it enters the battle
            currentState = intro;    
        }
        
        else if(currentState->getNextState() == "BattleState"){
            SoundManager::playSong("battle", true);
            SoundManager::setVolume("battle", 0.7);
            EnemyManager::cleanUp();
            battle= new ShipBattle();
            currentState = battle;
        }

        else if(currentState->getNextState() == "GameOverState") {
            currentState = gameOver;
        }
        // New Character Selection State
        else if(currentState->getNextState() == "SelectionState"){
            currentState = selectCharacter;
        }
        currentState->reset();
    }

}

//--------------------------------------------------------------

void ofApp::draw(){
    currentState->draw();
}

//--------------------------------------------------------------

void ofApp::keyPressed(int key){
    currentState->keyPressed(key);
}

//--------------------------------------------------------------

void ofApp::keyReleased(int key){
    currentState->keyReleased(key);
}

//--------------------------------------------------------------

void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------

void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------

void ofApp::mousePressed(int x, int y, int button){
    currentState->mousePressed(x, y, button);
}

//--------------------------------------------------------------

void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------

void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------

void ofApp::mouseExited(int x, int y){

}


//--------------------------------------------------------------

void ofApp::dragEvent(ofDragInfo dragInfo){ 

}

//--------------------------------------------------------------

void ofApp::windowResized(int w, int h) {

}

//--------------------------------------------------------------

void ofApp::gotMessage(ofMessage msg) {

}


//-------------------- Section for added utility methods -------

