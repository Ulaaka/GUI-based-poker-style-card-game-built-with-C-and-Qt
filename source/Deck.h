#ifndef DECK_H
#define DECK_H
#include "Card.h"


class Deck {
private:
    std::vector<Card> deckCards;
public:

    Deck() noexcept;
    void createDeck();
    void shuffle();
    Card dealCard();
    size_t cardsRemaining() const;
    void reset();
    std::vector<Card> getDeckCards();
    void insertCardBack(int i, const Card& card);
};
#endif // DECK_H
