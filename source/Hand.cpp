#include "Hand.h"
#include <QString>
#include <algorithm>
#include <map>
#include <unordered_map>
#include  <utility>
#include  <QDebug>


Hand::Hand() noexcept{

}

void Hand::dealHand(Deck& deck) {
    this->handCards.clear();
    deck.shuffle();
    for (int i = 0; i < 5; i++){
        Card dealtCard = deck.dealCard();
        this->handCards.emplace_back(dealtCard);
    }

}

void Hand::sortValue(){
    sort(handCards.begin(), handCards.end(),
         []( Card& item, Card& item2) {
             return item.getValue() < item2.getValue();
         });
}

void Hand::sortGroup(){
    std::map<int, int> occurence;
    for (auto& handCard : handCards)
        occurence[handCard.getValue()]++;

    stable_sort(handCards.begin(), handCards.end(),
                [&occurence](const Card& l, const Card& r) {
                    return occurence[l.getValue()] > occurence[r.getValue()];
                });
}

QString Hand::getBest(){
    findBest();
    return bestOfHand;
}

// return boolean result of flush, and the highest card in the hand
std::pair<bool, int> Hand::Flush() const{
    std::vector<Card> cards = handCards;

    QString vectorSuit = cards[0].getSuit();
    int suitCount = 1;
    int highest =  cards[0].getValue();

    for (size_t i = 1; i < cards.size(); i++){
        if (vectorSuit == cards[i].getSuit()){
            suitCount++;
        }

        if (highest < cards[i].getValue()){
            highest = cards[i].getValue();
        }
    }

    if (suitCount == 5){
        return {true, highest};
    } else {
        return {false, 0};
    }
}


// return boolean result of Straight, and the highest card in the hand
std::pair<bool, int> Hand::Straight() const{
    std::vector<Card> cards = handCards;

    // Hardcoded the Ace value
    if (cards[0].getValue() == 2 && cards[1].getValue() == 3 && cards[2].getValue() == 4 && cards[3].getValue() == 5 &&
        cards[4].getValue() == 14) {
        return {true, 5};
    }

    // Check if the values of cards are consecutive
    bool inOrderCons = true;
    for (size_t i = 1; i < cards.size(); ++i) {
        if (cards[i].getValue() != cards[i - 1].getValue() + 1) {
            inOrderCons = false;
            break;
        }
    }

    if (inOrderCons){
        return {true, cards.back().getValue()};
    }

    return {false, 0};
}

// return boolean result of four and three of a kind, and the repeated value (if false, 0) in the hand
// number is 3 or 4 depending the type
std::pair<bool, int> Hand::KindCount(int number) const{
    std::vector<Card> cards = handCards;

    // Count the occurence of value
    std::unordered_map<int, int> valueCounts;
    for (size_t i = 0; i < cards.size(); i++) {
        valueCounts[cards[i].getValue()]++;
    }

    for (const auto& entry : valueCounts) {
        if (entry.second == number) {
            return {true, entry.first};
        }
    }
    return {false, 0};
}

// return boolean of One Pair, the pair value, and the highest card in the hand
std::tuple<bool, int, int> Hand::OnePair() const{
    std::vector<Card> cards = handCards;


    std::unordered_map<int, int> valueCounts;
    for (size_t i = 0; i < cards.size(); i++) {
        valueCounts[cards[i].getValue()]++;
    }

    int theNUmberValue = 0;
    int highestRemaining = 0;

    for (const auto& it : valueCounts) {
        if (it.second == 2) {
            theNUmberValue = it.first;
        } else if (it.second == 1){
            // temp varaible to hold
            int temp = it.first;
            if (highestRemaining < temp){
                highestRemaining = temp;
            }
        }
    }

    if (theNUmberValue != 0){
        return {true, theNUmberValue, highestRemaining};
    } else {
        return {false, 0, 0};
    }

}

// return boolean of Two Pair, the pair values (ordered by value), and the highest card in the hand
std::tuple<bool, int, int, int> Hand::TwoPair() const{
    std::vector<Card> cards = handCards;

    std::unordered_map<int, int> valueCounts;
    for (size_t i = 0; i < cards.size(); i++) {
        valueCounts[cards[i].getValue()]++;
    }

    std::vector<int> FoundPairs;


    int fifth = 0;

    for (const auto& entry : valueCounts) {
        if (entry.second == 2) {
            FoundPairs.push_back(entry.first);
        } else if (entry.second == 1) {
            // Since the cards will be sorted by value, and suit
            fifth = entry.first;
        }
    }

    if (FoundPairs.size() == 2) {
        if (FoundPairs[0] < FoundPairs[1]) {
            std::swap(FoundPairs[0], FoundPairs[1]);
        }
        return {true, FoundPairs[0], FoundPairs[1], fifth};
    } else {
        return {false, 0, 0, 0};
    }

}

// return boolean of Full House, and the value of cards (Three of one value)
std::pair<bool, int> Hand::FullHouse() const{
    std::vector<Card> cards = handCards;

    std::unordered_map<int, int> valueCounts;
    for (size_t i = 0; i < cards.size(); i++) {
        valueCounts[cards[i].getValue()]++;
    }

    int twoCard = 0;
    int ThreeCard = 0;

    // Dependent on the fact that cards get sorted first
    for (const auto& entry : valueCounts) {
        if (entry.second == 2) {
            twoCard = entry.first;
        } else if (entry.second == 3) {
            ThreeCard = entry.first;
        }
    }

    if (twoCard != 0 && ThreeCard != 0) {
        return {true, ThreeCard};
    } else {
        return {false, 0};
    }
}

void Hand::setHand(const QVector<int>& cardValues){
    handCards.clear();
    for (auto val : cardValues) {
        handCards.emplace_back((val / 100), (val % 100));
    }
}

// returns the length of the hand
size_t Hand::length() const {
    return handCards.size();
}

// Funcs to be used for comparing hand cards , it1[i]
// kept getting does not provide a subscript operator error
Card& Hand::operator[](size_t index) {
    return handCards.at(index);
}

const Card& Hand::operator[](size_t index) const {
    return handCards.at(index);
}

void Hand::findBest(){
    sortValue();
    sortGroup();

    std::pair<bool, int> fourKind = KindCount(4);
    std::pair<bool, int> fullHouseResult = FullHouse();
    std::pair<bool, int> flushResult = Flush();
    std::pair<bool, int> straightResult = Straight();
    std::pair<bool, int> threeKindResult = KindCount(3);
    std::tuple<bool, int, int, int> twoPairResult = TwoPair();
    std::tuple<bool, int, int> onePairResult = OnePair();


    // Create four-character QString s
    if (flushResult.first  && straightResult.first){
        bestOfHand = "stfl";
        if (handCards.back().getValue() == 14){
            bestOfHand = "ryfl";
        }
    } else if (fourKind.first){
        bestOfHand = "four";
    } else if (fullHouseResult.first){
        bestOfHand = "full";
    } else if (flushResult.first){
        bestOfHand = "flsh";
    } else if (straightResult.first){
        bestOfHand = "strt";
    } else if (threeKindResult.first){
        qDebug() << "trio check" << threeKindResult;
        bestOfHand = "trio";
    } else if (std::get<0>(twoPairResult)){
        bestOfHand = "twop";
    } else if (std::get<0>(onePairResult)){
        bestOfHand = "pair";
    } else {
        bestOfHand = "high";
    }
}

// func to change card at index into the hand
void Hand::changeCard(int i, const Card& card){
    handCards[i] = card;
}


