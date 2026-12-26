#include "recievedState.h"

#include <vector>

static std::vector<std::string> splitString(const std::string orig, const std::string delim){
    std::vector<std::string> parts;

    size_t prev = 0;

    do{
        size_t delim_pos = orig.find(delim, prev);
        if(delim_pos == std::string::npos) break;

        parts.push_back(orig.substr(prev, delim_pos));
        prev = delim_pos + delim.length();
    }while(true);

    return parts;
}

Player::Player(const std::string &s){
}

RecievedState::RecievedState(const std::string &s){
    int ind = s.find("|");
    std::string global = s.substr(0, ind);
    std::string players = s.substr(ind);

    this->playerCount = std::stoi(global.substr(0,2));
    this->activePlayers = std::stoi(global.substr(3,2));
    this->pot = std::stoi(global.substr(6, 10));
    
    std::string table = global.substr(17, 10);
    for(int i = 0; i < 5; i++){
        this->tableCards[i].rank = table[2*i];
        this->tableCards[i].suiteId = table[2*i+1];
    }

    std::vector<std::string> parts = splitString(players, ":");
    for(int i = 0; i < parts.size(); i++){
        this->players.push_back(parts[i]);
    }
}