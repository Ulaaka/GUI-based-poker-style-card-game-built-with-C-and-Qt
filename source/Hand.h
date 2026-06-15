#ifndef HAND_H
#define HAND_H
#include "Deck.h"
#include "Card.h"
#include <vector>
#include <QVector>
#include <tuple>

class Hand {
private:
    std::vector<Card> handCards;
    QString bestOfHand;
public:
    Hand() noexcept;

    void dealHand(Deck& deck);
    void sortValue();
    void sortGroup();
    QString getBest();
    void findBest();
    void setHand(const QVector<int>& cardValues);
    std::pair<bool, int> Flush() const;
    std::pair<bool, int> Straight() const;
    std::pair<bool, int> KindCount(int number) const;
    std::tuple<bool, int, int> OnePair() const;
    std::tuple<bool, int, int, int> TwoPair() const;
    std::pair<bool, int> FullHouse() const;
    size_t length() const;
    Card& operator[](size_t index);
    const Card& operator[](size_t index) const;
    std::vector<Card>& getHandCards(){
        return handCards;
    }
    void changeCard(int i, const Card& card);
};

#endif // HAND_H
