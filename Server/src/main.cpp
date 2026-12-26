#include <iostream>
#include "game.h"
#include "card.h"
#include <io.h>
#include <fcntl.h>

#define STATIC_PLAYER_COUNT 4
    
int main(int argc, char *argv[]){
//        "2", "3", "4", "5", "6", "7",
//        "8", "9", "10", "J", "Q", "K", "A"
// "♠", "♥", "♦", "♣"
    //_setmode(_fileno(stdout), _O_U8TEXT);
    //std::setlocale(LC_ALL, "en_US.UTF-8");

    Transmiter t;
    std::vector<Connection> cons;

    for(int i = 0; i < STATIC_PLAYER_COUNT; i++){
        std::cout << "Waiting for player " + std::to_string(i + 1) << std::endl;
        cons.push_back(t.acceptConnection());
    }

    Game g(cons);
    
    g.startHand();

    g.startBetting();
    return 0; 
}