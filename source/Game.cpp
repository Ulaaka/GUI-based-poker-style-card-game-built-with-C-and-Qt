#include "Game.h"
#include "Player.h"
#include "Deck.h"
#include "Hand.h"
#include "Card.h"
#include <QDebug>
#include <QList>
#include <cstdlib>
#include <QHash>
#include <QCoreApplication>


Game::Game() noexcept{
}

void Game::startGame() {

    // Set the players, their scores and roundcount
    gameDeck.reset();
    player1 = Player(0, "Computer");
    player2 = Player(0, "Player");
    drawPlayer = Player(0, "Draw");

    player1.resetScore();
    player2.resetScore();
    drawPlayer.resetScore();
    roundCount = 0;
}

bool Game::dealNextRound() {
    if (gameDeck.cardsRemaining() < 10){
        return false;
    }
    roundCount++;

    // Deal hands for players ( one is a computer)
    player1.getHand().dealHand(gameDeck);
    player2.getHand().dealHand(gameDeck);

    return true;
}

// Func to find the winner of the round
Player& Game::winnerOfRound() {
    QHash<QString, int> dict;
    dict["ryfl"] = 1;
    dict["stfl"] = 2;
    dict["four"] = 3;
    dict["full"] = 4;
    dict["flsh"] = 5;
    dict["strt"] = 6;
    dict["trio"] = 7;
    dict["twop"] = 8;
    dict["pair"] = 9;
    dict["high"] = 10;


    int currentScore1 = player1.getScore();
    int currentScore2 = player2.getScore();


    int playerRank1 = dict[player1.getHand().getBest()];
    int playerRank2 = dict[player2.getHand().getBest()];

    auto it1 = player1.getHand();
    auto it2 = player2.getHand();

    // Check the rank of the hands
    if (playerRank1 < playerRank2){
        player1.incrementScore();
    } else if (playerRank1 > playerRank2){
        player2.incrementScore();
    } else {
        // if draw, check the rest of the returns
        if ("stfl" == player1.getHand().getBest()){
            auto res1 = it1.Flush();
            int highestVal1 = res1.second;

            auto res2 = it2.Flush();
            int highestVal2 = res2.second;

            if (highestVal1 > highestVal2){
                player1.incrementScore();
            } else {
                player2.incrementScore();
            }
        } else if ("four" == player1.getHand().getBest()){
            auto res1 = it1.KindCount(4);
            int highestVal1 = res1.second;

            auto res2 = it2.KindCount(4);
            int highestVal2 = res2.second;

            if (highestVal1 > highestVal2){
                player1.incrementScore();
            } else {
                player2.incrementScore();
            }
        } else if ("full" == player1.getHand().getBest()){

            auto res1 = it1.FullHouse();
            int highestVal1 = res1.second;

            auto res2 = it2.FullHouse();
            int highestVal2 = res2.second;

            if (highestVal1 > highestVal2){
                player1.incrementScore();
            } else {
                player2.incrementScore();
            }
        } else if ("flsh" == player1.getHand().getBest()){
            auto res1 = it1.Flush();
            int highestVal1 = res1.second;

            auto res2 = it2.Flush();
            int highestVal2 = res2.second;

            if (highestVal1 > highestVal2){
                player1.incrementScore();
            } else {
                player2.incrementScore();
            }

        } else if ("strt" == player1.getHand().getBest()){
            auto res1 = it1.Straight();
            int highestVal1 = res1.second;

            auto res2 = it2.Straight();
            int highestVal2 = res2.second;

            if (highestVal1 > highestVal2){
                player1.incrementScore();
            } else {
                player2.incrementScore();
            }

        } else if ("trio" == player1.getHand().getBest()){
            auto res1 = it1.KindCount(3);
            int highestVal1 = res1.second;

            auto res2 = it2.KindCount(3);
            int highestVal2 = res2.second;

            if (highestVal1 > highestVal2){
                player1.incrementScore();
            } else {
                player2.incrementScore();
            }

        }  else if ("twop" == player1.getHand().getBest()){
            auto res1 = it1.TwoPair();
            int highestVal1 = std::get<1>(res1);

            auto res2 = it2.TwoPair();
            int highestVal2 = std::get<1>(res2);

            if (highestVal1 > highestVal2){
                player1.incrementScore();
            } else if (highestVal1 < highestVal2){
                player2.incrementScore();
            } else {
                if (std::get<2>(res1) > std::get<2>(res2)){
                    player1.incrementScore();
                } else if (std::get<2>(res1) < std::get<2>(res2)){
                    player2.incrementScore();
                } else {
                    if (std::get<3>(res1) > std::get<3>(res2)){
                        player1.incrementScore();
                    } else if (std::get<3>(res1) < std::get<3>(res2)){
                        player2.incrementScore();
                    } else {
                        drawPlayer.incrementScore();
                    }
                    // draw
                }

            }
        } else if ("pair" == player1.getHand().getBest()){
            auto res1 = it1.OnePair();
            int highestVal1 = std::get<1>(res1);

            auto res2 = it2.OnePair();
            int highestVal2 = std::get<1>(res2);

            if (highestVal1 > highestVal2){
                player1.incrementScore();
            } else if (highestVal1 < highestVal2){
                player2.incrementScore();
            } else {
                if (std::get<2>(res1) > std::get<2>(res2)){
                    player1.incrementScore();
                } else if (std::get<2>(res1) < std::get<2>(res2)){
                    player2.incrementScore();
                } else {
                    drawPlayer.incrementScore();
                }
            }

        } else {
            // High Card comparing logic
            auto it1 = player1.getHand();
            auto it2 = player2.getHand();


            for (int i = it1.length() - 1; i >= 0; i--){
                if (it1[i].getValue() > it2[i].getValue()){
                    player1.incrementScore();
                    break;

                } else if (it1[i].getValue() < it2[i].getValue()){
                    player2.incrementScore();
                    break;
                }
            }
        }
    }

    if (player1.getScore() > currentScore1){
        return player1;
    } else if (player2.getScore() > currentScore2){
        return player2;
    } else {
        return drawPlayer;
    }
}

// Finc to find the overall winner
Player const& Game::overallWinner() const {
    if (player1.getScore() > player2.getScore()) {
        return player1;
    } else if (player1.getScore() < player2.getScore()){
        return player2;
    } else {
        return drawPlayer;
    }
}


int Game::currentRound() const {
    return roundCount;
}


void Game::resetGame() {
    startGame();
}

// Func to display the hand of the computer (player1Cards)
void Game::giveComHands(QList<QLabel*> player1Cards, QString folderPath, bool back){
    int i = 0;
    for (const auto& card : player1.getHand().getHandCards()) {
        QString pngName = card.formatCardName(card.getName());
        QString path = QString(folderPath).arg(pngName);

        if (back){
            // absolute path
            //path = "/Users/nyamdorjbat-erdene/Downloads/PNG-cards-1.3/back.png";
            //path = "../../../../../images/back.png";
            path = QCoreApplication::applicationDirPath() + "/images/back.png";
        }

        QPixmap pixmap(path);
        player1Cards[i]->setPixmap(pixmap);
        player1Cards[i]->setAlignment(Qt::AlignCenter);
        player1Cards[i]->setScaledContents(true);

        i++;
    }
}

Deck& Game::getGameDeck(){
    return gameDeck;
}

// Func to generate random number ( to be used to put swapped card back into the deck
int Game::randomNumber(int max, int min){
    // https://stackoverflow.com/questions/7560114/random-number-c-in-some-range
    // the code by Benjamin Lindley
    int range = max - min + 1;
    int num = rand() % range + min;
    return num;
}



