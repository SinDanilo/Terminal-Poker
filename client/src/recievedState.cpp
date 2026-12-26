#include "recievedState.h"

#include <vector>

static std::string splitString(const std::string orig, const std::string delim){
    std::vector<std::string> parts;

    size_t find = 0;

    find = orig.find(delim, find);
}

RecievedState::RecievedState(const std::string &s){
    int ind = s.find("|");
    std::string global = s.substr(0, ind);
    std::string players = s.substr(ind);

    this->playerCount = std::stoi(global.substr(0,2));
    this->activePlayers = std::stoi(global.substr(3,2));
    this->pot = std::stoi(global.substr(6, 10));
    
    std::string table = global.substr(17, 10);
}