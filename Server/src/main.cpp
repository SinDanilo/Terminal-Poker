#include <iostream>
#include "../include/Game.h"
#include "../include/Card.h"

int main(){
//        "2", "3", "4", "5", "6", "7",
//        "8", "9", "10", "J", "Q", "K", "A"
// "♠", "♥", "♦", "♣"
    Game g(3);
    std::vector<Player>& p = g.getPlayers();
    std::vector<Card>& t = g.getTable();
    g.startHand();

    t.emplace_back("10", "♠");
    t.emplace_back("J",  "♠");
    t.emplace_back("Q",  "♠");
    t.emplace_back("K",  "♠");
    t.emplace_back("2",  "♦");

    p[0].hand.push_back(Card("A", "♠"));
    p[0].hand.push_back(Card("3", "♥"));

    p[1].hand.push_back(Card("K", "♥"));
    p[1].hand.push_back(Card("K", "♦"));

    p[2].hand.push_back(Card("9", "♠"));
    p[2].hand.push_back(Card("8", "♠"));

    g.startBetting();
    return 0; 
}