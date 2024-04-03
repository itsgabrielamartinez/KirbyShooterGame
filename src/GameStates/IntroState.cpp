#include "IntroState.h"
//Use maps instead of a vector
IntroState::IntroState(){
    titleImage.load("Menu_Images/KirbyMenu.jpg");
    font.load("Fonts/Komigo.ttf", 90);

    Button* PlayButton = new Button(ofGetWidth()/2 - 100, ofGetHeight()/2, 250, 50, "", "Play");
    Button* PlayButton2 = new Button(ofGetWidth()/2 - 100, ofGetHeight()/2 + 100, 250, 50, "", "Pick a Kirby");

    buttons.push_back(PlayButton);
    buttons.push_back(PlayButton2); 
}

void IntroState::update() {
    if(buttons[0]->wasPressed()){           // This is the "Play" button
        SoundManager::stopSong("intro");
        this->setNextState("BattleState");
        this->setFinished(true);
    }
    if(buttons[1]->wasPressed()){           // This is the "Select Character" button
        SoundManager::stopSong("intro");
        SoundManager::playSong("ChooseMenu", false);
        this->setNextState("SelectionState");
        this->setFinished(true);
    }

   for(Button* button : buttons) {
        button->update(); //it's like ticking it, making it unpressed when you press it.
    }

}


void IntroState::draw(){
    ofSetBackgroundColor(ofColor::black);
    titleImage.draw((ofGetWidth() - titleImage.getWidth())/2, (ofGetHeight() - titleImage.getHeight())/2);
    font.drawString("Kirby   Invaders", ofGetWidth()/4 - 50, ofGetHeight()/4 + 100);

    //Draws All of the Buttons 
        for(Button* button : buttons){
            button->draw();
        }


}


void IntroState::keyPressed(int key){

}

void IntroState::mousePressed(int x, int y, int button){
    for (Button* button : buttons){
        button->setPressed(x, y);
    }
}




void IntroState::keyReleased(int key){
    
}

void IntroState::reset(){
    setFinished(false);
    setNextState("");
}

