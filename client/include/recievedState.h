#ifndef RECIEVED_STATE_H
#define RECIEVED_STATE_H

#include <string>
#include <vector>

#define MAX_CARDS 5

struct Card{
    char suiteId, rank;
};

struct Player{
    std::string name;
    int chips, currentBet;

    int cardCount;
    Card card[MAX_CARDS];
    char state;

    Player(const std::string &s);
};

struct RecievedState{
    int playerCount, activePlayers, pot;
    Card tableCards[5];
    std::vector<Player> players;

    RecievedState(const std::string &s);
};

#endif /* RECIEVED_STATE_H */
