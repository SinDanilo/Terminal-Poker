#include "player.h"

void Player::sendDisplayData(const std::string &s){
    std::string final = "S!" + s;
    (*this->c) << final;
}

std::string Player::requestInput(){
    std::string req = "R!bet";
    (*this->c) << req;

    std::string resp;
    (*this->c) >> resp;

    return resp;
}

Player::Player(std::string name, int chips, Connection *c)
: c(c){
    this->name = name;
    this->chips = chips;
}

int Player::bet(int minBet) {
    std::string s;
/*
    std::cout << "\n  YOUR TURN: ";
    if (minBet == 0)
        std::cout << "CHECK";
    else
        std::cout << "CALL $" << minBet;

    std::cout << R"(

  [F] FOLD    [C] CALL    [R] RAISE    [A] ALL-IN

  > )";

*/
    //std::cout << (this->name + "\'s turn: ");
    s = this->requestInput();

    // FOLD
    if (s == "f" || s == "F") {
        folded = true;
        currentBet = 0;
        return 0;
    }

    // CALL
    else if (s == "c" || s == "C") {
        int a = chips;

        currentBet += minBet;

        if (a < minBet) {
            allIn = true;
            currentBet -= minBet;
            currentBet += a;
            chips = 0;
            totalContribution += a;
            return a;
        }

        chips -= minBet;
        totalContribution += minBet;
        return minBet;
    }

    // RAISE
    else if (s == "r" || s == "R") {
        //std::cout << "  Raise to: $";

        int a = std::stoi(this->requestInput());

        if (a <= minBet) {
            //std::cout << "Incorrect input\n";
            return -1;
        }

        currentBet += a;

        if (a > chips) {
            a = chips;
            chips = 0;
            currentBet -= (currentBet - a); // replaced below
            allIn = true;
            totalContribution += a;
            return a;
        }
        totalContribution += a;
        chips -= a;
        return a;
    }

    // ALL-IN
    else if (s == "a" || s == "A") {
        int a = chips;
        currentBet += a;
        totalContribution += a;
        chips = 0;
        allIn = true;
        return a;
    }

    //std::cout << "Incorrect input\n";
    return -1;
}