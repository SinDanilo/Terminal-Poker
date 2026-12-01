#pragma once

#include <vector>
#include "Card.h"
#include "Player.h"


class HandEvaluator {
public:

    static std::vector<int> evaluateHand(const std::vector<Card>& cards);

    static int betterHand(const std::vector<int>& hand1, const std::vector<int>& hand2);

    static void evaluateWinner(std::vector<Player>& players, std::vector<Card>& table, int pot);

    static int isWinner(std::vector<std::vector<int>>& playerHands, std::vector<int>& hand, int except, std::vector<int>& winners);

    static void splitPot(std::vector<Player>& players, int playerPos, int pot, int splitType, std::vector<int>& winners);
};
