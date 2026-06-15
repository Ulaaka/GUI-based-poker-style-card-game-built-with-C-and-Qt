#include "Card.h"
#include <QString>


// Implementation of default constructor
Card::Card() noexcept{
    suit = 0;
    value = 0;
}

// Custom constructor
Card::Card(int suitArg, int valueArg){
    suit = suitArg;
    value = valueArg;

    if ((suit < 1) || (suit > 4) || (value < 1) || (value > 14)) {
        this->suit = 0;
        this->value = 0;
    }
}

int Card::getValue() const{
    return value;
}

QString Card::getSuit() const{
    QString suitString;

    if (suit == 1){
        suitString = "Clubs";
    } else if (suit == 2){
        suitString = "Diamonds";

    } else if (suit == 3){
        suitString = "Hearts";

    } else if (suit == 4){
        suitString = "Spades";
    } else {
        return "InvalidSuit";
    }

    return suitString;

}
// Func to return names of the cards
QString Card::getName() const{
    QString name;
    if (value <= 10 && value >=2){
        name = QString::number(value) + "Of" + getSuit();
    } else {
        QString valueName;
        if (value == 1 || value == 14){
            valueName = "Ace";
        } else if (value == 11){
            valueName = "Jack";
        } else if (value == 12){
            valueName = "Queen";
        } else if (value == 13){
            valueName = "King";
        } else {
            valueName = "Unknown";
        }
        name = valueName + "Of" + getSuit();
    }
    return name;
}
int Card::getNumber() const{

    int number;
    number = suit * 100 + value;
    return number;
}


void Card::setValue(int newValue){
    value = newValue;
}

void Card::setValueAccess(int newValue){
    setValue(newValue);
}

// Func to find the png images, by their names
// modify values returned from getName to match png names
QString Card::formatCardName(const QString &input) const{
    QString result;

    for (int i = 0; i < input.length(); i++) {
        QChar ch = input[i];
        if (ch.isUpper() && i != 0) {
            result += "_";
        }
        result += ch.toLower();
    }

    return result;
}



