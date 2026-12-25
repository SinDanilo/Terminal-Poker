#include "game.h"
#include "evaluate_winner.h"

Game::Game(int playerCount){
    this->playerCount = playerCount;
    this->activePlayers = playerCount;
    this->smallBlindPos = -1;
    this->smallBlind = 50;
    this->bigBlind = 100;
    this->deck = Deck();
    for(int i = 0; i < playerCount; i++){
        std::string s = "Player" + std::to_string(i+1);
        this->players.emplace_back(s, 5000);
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
    refreshStateForPlayers(-1);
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
                refreshStateForPlayers(-1);
                evaluateWinner();
                return;
            }
            int pom = curr_bet;
            //std::cout << " Player" << pos + 1<< " Turn" << std::endl;
            int bet = p.bet(curr_bet - p.currentBet);
            while(bet == -1) bet = p.bet(curr_bet - p.currentBet);
            //this->pot += bet - pom;
            refreshStateForPlayers(pos);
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
    refreshStateForPlayers(-1);
}

std::vector<Player>& Game::getPlayers(){
    return this->players;
}

std::vector<Card>& Game::getTable(){
    return this->table;
}

// player count -- activePlayer -- pot -- table -- p.name - p.chips - p.bet - p.hand - p.folded il allin 
void Game::refreshStateForPlayers(int activePlayer){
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
   //Formatira string
    for(Player& p : this->players){
        std::string s = "";
        s += std::to_string(this->playerCount);
        s += std::to_string(activePlayer);

        //pot
        std::string pom = std::to_string(this->pot);
        s += pom;
        for(int i = 0; i < 10 - pom.size(); i++) s += "`";
    
        //FORMATIRA STRING
        //table
        for(int i = 0; i < 5; i++){
            if(i < this->table.size()){
                s += table[i].rank;
                s += table[i].suit;
            }else{
                s += "??";
            }
        }
        
        //players
        for(Player& p : this->players){
            s += p.name;
            for(int i = 0; i < 32 - p.name.size(); i++) s += "`";

            std::string pom = std::to_string(p.chips);
            s += pom;
            for(int i = 0; i < 10 - pom.size(); i++) s += "`";

            pom = std::to_string(p.currentBet);
            s += pom;
            for(int i = 0; i < 10 - pom.size(); i++) s += "`";

            if((activePlayer != -1) && (&p == &(this->players[activePlayer]) || !p.hidden)){
                s += p.hand[0].rank;
                s += p.hand[0].suit;
                s += p.hand[1].rank;
                s += p.hand[1].suit;
            }else{
                s += "????";
            }

            if(p.folded){
                s += "F";
            }else if(p.allIn){
                s += "A";
            }else{
                s += ".";
            }
            std::cout << s << std::endl;
        }
    }
    
}