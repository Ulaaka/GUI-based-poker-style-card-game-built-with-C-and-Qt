#ifndef GAME_H
#define GAME_H
#include "Player.h"
#include "Deck.h"
#include <QLabel>
#include <tuple>
#include <string>
#include <QList>
#include <QString>
class Game {
private:
    Player player1;
    Player player2;
    Player drawPlayer;
    Deck gameDeck;
    int score;
public:

    Game() noexcept;
    Game(int number, QString name1, QString name2);

    int roundCount;
    void startGame();
    bool dealNextRound();
    Player& winnerOfRound();
    Player const& overallWinner() const;
    int currentRound() const;
    void resetGame();
    void giveComHands(QList<QLabel*> player2Cards, QString folderPath, bool back);
    Player& getPlayer1(){
        return player1;
    }
    Player& getPlayer2(){
        return player2;
    }
    Deck& getGameDeck();
    int randomNumber(int max, int min);
};
#endif // GAME_H
