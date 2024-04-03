#include "SelectState.h"
#include "ofApp.h"
#include "playerShip.h"

CharSelect::CharSelect(){
    titleImage.load("Menu_Images/CharacterMenu.png");
    titleFont.load("Fonts/Komigo.ttf", 85);
    textFont.load("Fonts/Komigo.ttf", 45);

    Button* ChangeButton = new Button(ofGetWidth()/2 - 100, ofGetHeight()/2 + 100, 250, 50, "", "Change Kirby");
    Button* BackButton = new Button(ofGetWidth()/2 - 100, ofGetHeight()/2 + 200, 250, 50, "", "Done!");

    buttons.push_back(ChangeButton);
    buttons.push_back(BackButton);
    ship.load("ShipModels/KirbyShip.png"); // default

    SoundManager::playSong("Choose", false);
}

void CharSelect::update() {

    // Changes the character per button press
    if(buttons[0]->wasPressed()){
        if(ofApp::SelectedPlayerSprite == 0){
            ofApp::SelectedPlayerSprite = 1; 
            ship.load("ShipModels/KirbyLink.png");
            
        } else if(ofApp::SelectedPlayerSprite == 1){
            ofApp::SelectedPlayerSprite = 0; 
            ship.load("ShipModels/KirbyShip.png");

        }
    }
    if(buttons[1]->wasPressed()){
        SoundManager::playSong("intro", false);
        this->setNextState("IntroState");    //Button for returning to main menu
        this->setFinished(true);
    }
    
   for(Button* button : buttons) {
        button->update();
    }

}

void CharSelect::draw(){
    ofSetBackgroundColor(ofColor::black);
    titleImage.draw((ofGetWidth() - titleImage.getWidth()) / 2, (ofGetHeight() - titleImage.getHeight()) / 2);
    ofSetColor(ofColor::black);
    titleFont.drawString("Select YOUR Kirby", ofGetWidth() / 2 - titleFont.stringWidth("Select YOUR Kirby") / 2, 200);

    //Draws All of the Buttons 
    for(Button* button : buttons){
        button->draw();
    }

    ship.draw((ofGetWidth() - ship.getWidth()) / 2 + 5, ofGetHeight() / 2 - 140, ship.getWidth()*1.20, ship.getHeight()*1.20);

    }


void CharSelect::keyPressed(int key){

}

void CharSelect::mousePressed(int x, int y, int button){
    for (Button* button : buttons){
        button->setPressed(x, y);
    }
}

void CharSelect::keyReleased(int key){
    
}

void CharSelect::reset(){
    setFinished(false);
    setNextState("");
}
