#ifndef DECK_H
#define DECK_H

#include "card.h"
#include <algorithm>
#include <random>

class Deck {
private:
    std::vector<Card> deck;
    int counter;

public:
    Deck();

    void shuffle();
    void dealCards(int n, std::vector<Card>& v);
};

#endif