#include "Deck.h"
using namespace std;
#include <vector>
#include <algorithm>
#include <random>
#include <iterator>
#include <QDebug>


Deck::Deck() noexcept{
    createDeck();
}

void Deck::createDeck(){
    deckCards.clear();
    for (int i = 1; i < 5; i++){
        for (int j = 2; j < 15; j++){
            deckCards.emplace_back(i, j);
        };
    };
}

// Func to shuffle the deck
void Deck::shuffle(){
    // https://stackoverflow.com/questions/6926433/how-to-shuffle-a-stdvector
    auto rng = std::mt19937 { std::random_device{}() };
    std::shuffle(std::begin(deckCards), std::end(deckCards), rng);
}

// Func to deal a card
Card Deck::dealCard(){
    Card first = deckCards.front();
    deckCards.erase(deckCards.begin());
    if (deckCards.empty()){
        reset();
    }
    return first;
}
// Func to find the cards remaining
size_t Deck::cardsRemaining() const{
    size_t vectorSize = deckCards.size();
    return vectorSize;
}

void Deck::reset(){
    createDeck();
    shuffle();
}

std::vector<Card> Deck::getDeckCards(){
    return deckCards;
}
// Func to insert the swapped card back in
void Deck::insertCardBack(int i, const Card& card){
    deckCards.insert(deckCards.begin() + i, card);
}

