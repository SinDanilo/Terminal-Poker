#include "game.h"
#include "evaluate_winner.h"
#include "comms.h"

Game::Game(std::vector<Connection> &cons){
    this->playerCount = cons.size();
    this->activePlayers = this->playerCount;
    this->smallBlindPos = -1;
    this->smallBlind = 50;
    this->bigBlind = 100;
    this->deck = Deck();
    for(int i = 0; i < this->playerCount; i++){
        std::string s = "Player" + std::to_string(i+1);
        this->players.emplace_back(s, 5000, &cons[i]);
    }
}



void Game::startHand(){
    this->gameState = GameState::Preflop;
    this->activePlayers = this->playerCount;
    this->smallBlindPos = (this->smallBlindPos + 1) % (this->playerCount);
    this->deck.shuffle();
    //brise pa deluje sve ruke
    this->table.clear();
    this->pot = 0;
    for(Player& p : players){
        p.hand.clear();
        deck.dealCards(2, p.hand);
        p.currentBet = 0;
        p.folded = false;
        p.allIn = false;
        p.hidden = true;
        p.totalContribution = 0;
    }

    //startBetting();
}

void Game::startBetting(){ 
    int curr_bet = 0;
    if(this->gameState == GameState::Preflop){
        curr_bet = this->bigBlind;
        int pos = (this->smallBlindPos);
        this->players[pos].currentBet = this->smallBlind;
        this->players[pos].totalContribution = this->smallBlind;
        this->players[pos].chips -= smallBlind;

        pos = (pos+1)%this->playerCount;
        this->players[pos].currentBet = this->bigBlind;
        this->players[pos].totalContribution = this->bigBlind;
        this->players[pos].chips -= bigBlind;
    }
    refreshStateForPlayers();
    bool raised = true;
    bool firstRound = true;
    
    while(raised){
        raised = false;

        for(int i = 0; i < players.size(); i++){

            int pos = (this->smallBlindPos+2+i)%(this->playerCount);

            Player& p = players[pos];
            if(p.chips < 0) p.folded = true;
            if(p.folded || p.allIn){
                //std::cout << " Curr pos" << pos + 1<< " Skipped" << std::endl;
                continue;
            }
            if((p.currentBet == curr_bet) && !firstRound){
                raised = false;
                break;
            }
            if(this->activePlayers == 1){
                if(p.currentBet != curr_bet){
                    int pom = curr_bet;
                    //std::cout << " Player" << pos + 1<< " Turn" << std::endl;
                    int bet = p.bet(curr_bet - p.currentBet);
                    while(bet == -1) bet = p.bet(curr_bet - p.currentBet);
                    this->pot += bet - pom;
                }
                refreshStateForPlayers();
                evaluateWinner();
                return;
            }
            int pom = curr_bet;
            //std::cout << " Player" << pos + 1<< " Turn" << std::endl;
            int bet = p.bet(curr_bet - p.currentBet);
            while(bet == -1) bet = p.bet(curr_bet - p.currentBet);
            refreshStateForPlayers();
            //this->pot += bet - pom;
            if(p.folded || p.allIn){
                this->activePlayers--;
                //continue; //foldovao je player
            }
            
            if(p.currentBet > curr_bet){
                curr_bet = p.currentBet;
                raised = true;
            }
            //std::cout << "curr_bet " << curr_bet << " Active pl " << activePlayers << std::endl; 
        }
        firstRound = false;
    }

    for(Player& p : players) p.currentBet = 0;
    if(this->gameState == GameState::Preflop){
        this->deck.dealCards(3, table);
        this->gameState = GameState::Flop;
    }else if(gameState == GameState::Flop){
        this->deck.dealCards(1, table);
        this->gameState = GameState::Turn;
    }else if(gameState == GameState::Turn){
        this->deck.dealCards(1, table);
        this->gameState = GameState::River;
    }else if(gameState == GameState::River){
        evaluateWinner();
        return;
    }
    startBetting();
}


void Game::evaluateWinner(){
    //std::cout << "KRAJ" << std::endl;
    this->pot = 0;
    this->deck.dealCards(5-this->table.size(), this->table);
    for(Player& p : this->players){
        this->pot += p.totalContribution;
        if(!p.folded) p.hidden = false;
    }

    HandEvaluator::evaluateWinner(this->players, this->table, this->pot);
    refreshStateForPlayers();
}

std::vector<Player>& Game::getPlayers(){
    return this->players;
}

std::vector<Card>& Game::getTable(){
    return this->table;
}

/*
std::cout << std::endl;
std::cout << std::endl;
//std::cout << " Player" << activePlayer << " Turn" << std::endl;
//temp draw fja
for(Card& c : this->table){
    std::cout << c.rank << " " << c.suit << " ";
}
std::cout << std::endl;

for(Player& p : this->players){
    //std::cout << p.hand.size();
    std::cout << p.name << " " << p.hand[0].rank <<  p.hand[0].suit << " " << p.hand[1].rank << p.hand[1].suit << std::endl;
    std::cout << p.chips << " " << p.currentBet;
    if(p.folded) std::cout << " Folded";
    if(p.allIn) std::cout << " All In";
    std::cout << std::endl;
}
*/
// player count:activePlayer:pot:table:p.name - p.chips - p.bet - p.hand - p.folded il allin 



void Game::refreshStateForPlayers(){
    // playerCount:activePlayer:pot:table
    const char *format = "%02d:%02d:%010d:";
    char buffer[256];
    snprintf(buffer, sizeof(buffer), format, this->playerCount, this->activePlayers, this->pot);
    
    
    for(Player &q : this->players){
        std::string package(buffer);

        //table
        for(int i = 0; i < 5; i++){
            if(i < this->table.size()){
                package += (table[i].rank != "10" ? table[i].rank : "1");
                package += conv::suiteToInt(table[i].suit);
            }else{
                package += "??";
            }
        }
        
        package += '|';
        //players
        for(int i = 0; i < this->players.size(); i++){
            Player& p = this->players.at(i);

            package += p.name;
            for(int i = 0; i < 32 - p.name.size(); i++) package += " ";

            std::string pom = std::to_string(p.chips);
            package += pom;
            for(int i = 0; i < 10 - pom.size(); i++) package += " ";

            pom = std::to_string(p.currentBet);
            package += pom;
            for(int i = 0; i < 10 - pom.size(); i++) package += " ";

            if((&p == &q) || !p.hidden){
                package += (p.hand[0].rank != "10" ? p.hand[0].rank : "1");
                package += conv::suiteToInt(p.hand[0].suit);
                package += (p.hand[1].rank != "10" ? p.hand[1].rank : "1");
                package += conv::suiteToInt(p.hand[1].suit);
            }else{
                package += "????";
            }

            if(p.folded){
                package += "F";
            }else if(p.allIn){
                package += "A";
            }else{
                package += ".";
            }

            if(i != this->players.size() - 1) package += ':';
        }
        q.sendDisplayData(package);
    }
}