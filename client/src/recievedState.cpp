#include "recievedState.h"

static std::vector<std::string> splitString(const std::string orig, const std::string delim){
    std::vector<std::string> parts;

    size_t prev = 0;

    do{
        size_t delim_pos = orig.find(delim, prev);
        if(delim_pos == std::string::npos) break;

        parts.push_back(orig.substr(prev, delim_pos));
        prev = delim_pos + delim.length();
    }while(true);

    parts.push_back(orig.substr(prev));
    return parts;
}

static std::string trimString(const std::string &s){
    int start = 0, end = s.length() - 1;
    for(;start < s.length(); start++){
        if(s[start] != ' ') break;
    }
    for(;end >= 0; end--){
        if(s[end] != ' ') break;
    }

    return s.substr(start, end - start);
}

Player::Player(const std::string &s){
    // std::vector<std::string> parts = splitString(s, ":");
    this->name = s.substr(0, 32);
    this->chips = std::stoi(s.substr(32, 10));
    this->currentBet = std::stoi(s.substr(42, 10));
    this->cardCount = 0;
    
    const std::string str = s.substr(52, s.length()-52-1);
    for(int i = 0; i < str.size()/2; i++){
        this->card[i].rank = str[2*i];
        this->card[i].suiteId = str[2*i+1];
        cardCount++;
    }

    this->state = s.substr(s.length()-1)[0];
}

RecievedState::RecievedState(const std::string &s){
    int ind = s.find("|");
    std::string global = s.substr(0, ind);
    std::string players = s.substr(ind+1);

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