#include <iostream>
#include "game.h"
#include "card.h"
#include <io.h>
#include <fcntl.h>

    
int main(int argc, char *argv[]){
//        "2", "3", "4", "5", "6", "7",
//        "8", "9", "10", "J", "Q", "K", "A"
// "♠", "♥", "♦", "♣"
    //_setmode(_fileno(stdout), _O_U8TEXT);
    std::setlocale(LC_ALL, "en_US.UTF-8");
    Game g(4);
    //std::vector<Player>& p = g.getPlayers();
    //std::vector<Card>& t = g.getTable();
    g.startHand();

    g.startBetting();
    return 0; 
}