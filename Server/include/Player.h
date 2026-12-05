#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include <string>
#include "Card.h"

class Player {
public:
    std::string name;
    int chips = 1000;

    std::vector<Card> hand;
    Player(std::string name, int chips);

    bool folded = false;
    bool allIn = false;
    bool hidden = true;

    int currentBet = 0;
    int totalContribution = 0;
    int bet(int minBet);
};

#endif