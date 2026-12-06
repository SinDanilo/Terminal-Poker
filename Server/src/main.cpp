#include <iostream>
#include "../include/Game.h"
#include "../include/Card.h"

int main(){
//        "2", "3", "4", "5", "6", "7",
//        "8", "9", "10", "J", "Q", "K", "A"
// "♠", "♥", "♦", "♣"
    Game g(4);
    //std::vector<Player>& p = g.getPlayers();
    //std::vector<Card>& t = g.getTable();
    g.startHand();

    g.startBetting();
    return 0; 
}