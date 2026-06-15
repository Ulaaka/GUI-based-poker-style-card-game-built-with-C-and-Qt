#ifndef CARD_H
#define CARD_H
#include <QString>


class Card {
private:
    int value;
    int suit;
    void setValue(int newValue);
public:
    Card() noexcept;
    // Card value is given as int first
    // The ace value is initially 14
    Card(int suit, int value);
    int getValue() const;
    QString getSuit() const;
    QString getName() const;
    int getNumber() const;
    void setValueAccess(int newValue);
    QString formatCardName(const QString &input) const;

};
#endif // CARD_H
