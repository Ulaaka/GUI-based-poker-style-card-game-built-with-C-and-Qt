#include "Player.h"
#include <QString>
// default constructor
Player::Player() noexcept{
}


Player::Player(int sc, QString na): playerScore(sc), playerName(na){

}

void Player::resetScore(){
    playerScore = 0;

}
void Player::incrementScore(){
    playerScore = playerScore+ 1;
}

QString Player::getName() const{
    return playerName;
}

int Player::getScore() const{
    return playerScore;

}

Hand& Player::getHand(){
    return playersHand;
}


