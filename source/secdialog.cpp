#include "secdialog.h"
#include "ui_secdialog.h"
#include <QPixmap>
#include <QLabel>
#include <QDir>
#include <QDebug>
#include "Game.h"
#include "Player.h"
#include "Deck.h"
#include "Hand.h"
#include "FlipLabel.h"
#include "finishdialog.h"

SecDialog::SecDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SecDialog)
{
    ui->setupUi(this);

    // start the game
    game.startGame();

    // player1Cards cards correspond to the computer
    player1Cards = {
        ui->card1,
        ui->card2,
        ui->card3,
        ui->card4,
        ui->card5
    };

    // player2Cards cards correspond to the player
    player2Cards = {
        ui->card1_1,
        ui->card1_2,
        ui->card1_3,
        ui->card1_4,
        ui->card1_5
    };

    // start the game cycle
    gameCycle();
}

SecDialog::~SecDialog()
{
    delete ui;
}

void SecDialog::gameCycle(){
    if (game.dealNextRound()) {
        swapCount = 1;
        // Displaying necessary info on the window
        ui->roundNumber->setText(QString::number(game.roundCount));
        ui->playerScoreNumber->setText(QString::number(game.getPlayer2().getScore()));
        ui->comScoreNumber->setText(QString::number(game.getPlayer1().getScore()));
        ui -> comRank->setText("");
        ui -> playerRank->setText("");
        ui->winnerRound->setText("");

        // Setting the colors of the buttons
        ui->pushButton->setStyleSheet("background-color: #4D5C74;");
        ui->pushButton_2->setStyleSheet("background-color: #4D5C74;");
        ui->pushButton_3->setStyleSheet("background-color: #4D5C74;");
        ui->pushButton_4->setStyleSheet("background-color: #4D5C74;");
        ui->pushButton_5->setStyleSheet("background-color: #4D5C74;");
        ui->pushButton_6->setStyleSheet("background-color: #4D5C74;");
        ui->pushButton_7->setStyleSheet("background-color: #4D5C74;");
        ui->pushButton_6->setEnabled(true);


        //QPixmap backImage("../../../../../images/back.png");
        QPixmap backImage(QCoreApplication::applicationDirPath() + "/images/back.png");

        folderPath = QCoreApplication::applicationDirPath() + "/images/%1.png";

        // Hiding the computer's hand cards for now
        game.giveComHands(player1Cards, folderPath, true);

        // Displaying the player's hand cards
        int j = 0;
        for (const auto& card : game.getPlayer2().getHand().getHandCards()) {

            QString pngName = card.formatCardName(card.getName());
            QString path = QString(folderPath).arg(pngName);

            QPixmap frontImage(path);
            player2Cards[j]->setCardFaces(frontImage, backImage, path);
            player2Cards[j]->setScaledContents(true);
            player2Cards[j]->easyFlip();
            j++;
        }

        // Enable the buttons for swapping unless round 5
        if (game.roundCount != 5){
            ui->pushButton->setEnabled(true);
            ui->pushButton_2->setEnabled(true);
            ui->pushButton_3->setEnabled(true);
            ui->pushButton_4->setEnabled(true);
            ui->pushButton_5->setEnabled(true);
        }

    } else {
        // if less than 10 cards remaaining, switch to the finishdialog to display the result
        hide();
        finishdialog = new finishDialog(game, this);
        finishdialog->show();
    }
}

// Function for swapping
// the number corresponds to the card order in the hand
void SecDialog::swapCard(int number){

    int sizeRemaining = game.getGameDeck().cardsRemaining();
    // Current card
    Card existingCard = game.getPlayer2().getHand().getHandCards()[number];

    // generating random number given the size
    int randomNum = game.randomNumber(sizeRemaining - 1, 0);

    // Push back at random index to the deck (swapped card)
    // kept getting the cope of the deck, so created insertCardBack func in the deck
    game.getGameDeck().insertCardBack(randomNum, existingCard);

    // The new card
    Card chosenCard = game.getGameDeck().dealCard();

    // Put it at correspinding the index
    game.getPlayer2().getHand().changeCard(number, chosenCard);

    // Setting the new image on the label
    QString pngName = chosenCard.formatCardName(chosenCard.getName());
    QString path = QString(folderPath).arg(pngName);

    QPixmap pixmap(path);
    player2Cards[number]->setPixmap(pixmap);
    player2Cards[number]->setAlignment(Qt::AlignCenter);
    player2Cards[number]->setScaledContents(true);

    // fixed the multiple clicking of button to change the image by updating
    //player2Cards[number]->update();

}

// button to reveal cards and find winner
void SecDialog::on_pushButton_6_clicked()
{
    // Reveal the hands of the computer
    game.giveComHands(player1Cards, folderPath, false);

    update();

    // Display the information on the screen
    ui -> comRank->setText(converterOfBest(game.getPlayer1().getHand().getBest()));
    ui -> playerRank->setText(converterOfBest(game.getPlayer2().getHand().getBest()));
    Player winner = game.winnerOfRound();
    ui->winnerRound->setText(winner.getName());

    // Disable the buttons after finding the winner to keep the logic intact
    ui->pushButton->setEnabled(false);
    ui->pushButton_2->setEnabled(false);
    ui->pushButton_3->setEnabled(false);
    ui->pushButton_4->setEnabled(false);
    ui->pushButton_5->setEnabled(false);
    ui->pushButton_6->setEnabled(false);

}

// The functions below until on_pushButton_5_clicked calls the swapping logic for respective card
// once the button is clicked
void SecDialog::on_pushButton_clicked()
{
    if (swapCount <= 3 && game.currentRound() != 5){
        swapCard(0);
        swapCount++;
    }
}

void SecDialog::on_pushButton_2_clicked()
{
    if (swapCount <= 3 && game.currentRound() != 5){
        swapCard(1);
        swapCount++;
    }
}

void SecDialog::on_pushButton_3_clicked()
{
    if (swapCount <= 3 && game.currentRound() != 5){
        swapCard(2);
        swapCount++;
    }
}

void SecDialog::on_pushButton_4_clicked()
{
    if (swapCount <= 3 && game.currentRound() != 5){
        swapCard(3);
        swapCount++;
    }
}

void SecDialog::on_pushButton_5_clicked()
{
    if (swapCount <= 3 && game.currentRound() != 5){
        swapCard(4);
        swapCount++;
    }
}

// Play the next round
void SecDialog::on_pushButton_7_clicked()
{
    gameCycle();
}

// Convert the four-character QString to a full name
QString SecDialog::converterOfBest(QString best){
    QString fullName;
    if (best == "ryfl") {
        fullName = "Royal Flush";
    } else if (best == "stfl") {
        fullName = "Straight Flush";
    } else if (best == "four") {
        fullName = "Four of a Kind";
    } else if (best == "full") {
        fullName = "Full House";
    } else if (best == "flsh") {
        fullName = "Flush";
    } else if (best == "strt") {
        fullName = "Straight";
    } else if (best == "trio") {
        fullName = "Three of a Kind";
    } else if (best == "twop") {
        fullName = "Two Pair";
    } else if (best == "pair") {
        fullName = "One Pair";
    } else {
        fullName = "High Card";
    }
    return fullName;
}


