#ifndef PLAYER_H
#define PLAYER_H
#include <QString>
#include "Hand.h"

class Player {
private:
    int playerScore;
    QString playerName;
    Hand playersHand;
public:

    Player() noexcept;
    Player(int sc, QString na);
    void resetScore();
    void incrementScore();
    Hand& getHand();
    QString getName() const;
    int getScore() const;

};
#endif // PLAYER_H
