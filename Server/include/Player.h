#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include <string>
#include "card.h"
#include "networking.h"

class Player {
private:
    Connection *c;
public:
    std::string name;
    int chips = 1000;

    std::vector<Card> hand;
    Player(std::string name, int chips, Connection *c);

    bool folded = false;
    bool allIn = false;
    bool hidden = true;

    int currentBet = 0;
    int totalContribution = 0;
    int bet(int minBet);

    //Connection &getConnection();
    void sendDisplayData(const std::string &s);
    std::string requestInput();
};

#endif