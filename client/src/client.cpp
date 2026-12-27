#include <iostream>
#include <vector>
#include "networking.h"
#include "comms.h"
#include "system/io.h"
#include "recievedState.h"



console_info GlobalConsoleInfo;

static inline void setCursorPossition(int x, int y){
    char c[16];
    x++; y++;

    int maxRows = GlobalConsoleInfo.Rows;
    int maxCols = GlobalConsoleInfo.Cols;
    
    if(x > maxCols) x = maxCols;
    if(y > maxRows) y = maxRows;

    snprintf(c, sizeof(c), ESC_SEQ "%d;%dH", (y), (x));
    PrintA(c);
}

static void writeResponse(std::string s){
    setCursorPossition(0,0);
    PrintA(ESC_CLEAR_LINE);
    setCursorPossition(0,0);

    PrintA(s.c_str());
}

static void refreshScreen(const RecievedState &rs){
    std::string resp = "";
    setCursorPossition(0,1);
    int startY = 1+1;
    int startX = 4;

    for(int i = 1; i < GlobalConsoleInfo.Rows; i++){
        resp += ESC_CLEAR_LINE;

        if(i > startY){
            if(i - startY - 1< rs.playerCount){
                for(int j = 0; j < startX; j++){
                    resp += " ";
                }
    
                const Player &p = rs.players[i-startY-1];
                resp += "Name: ";
                resp += p.name;
                resp += "|";
                resp += "Chips: ";
                resp += std::to_string(p.chips);
                resp += "CurrentBet: ";
                resp += std::to_string(p.currentBet);
                
                for(int i = 0; i < p.cardCount; i++){
                    std::string temp = "";
                    temp += p.card[i].rank;
                    if(temp[0] == '1') temp += '0';
                    else temp += " ";
    
                    resp += conv::intToSuite(p.card[i].suiteId);
                    resp += " ";
                }
    
                resp += p.state;
            }
        }

        if(i != GlobalConsoleInfo.Rows - 1) resp += "\r\n";
    }
    setCursorPossition(0, 0);
    PrintA(resp.c_str());
}

static std::string requestInput(std::string req){
    std::string inp = "";
    const std::string req = "Requesting input (" + req + "): ";
    char c;
    
    do{
        setCursorPossition(0,0);
        PrintA(ESC_CLEAR_LINE);
        PrintA(req.c_str());
        PrintA(inp.c_str());
        
        c = io_ReadByte();
        if(c == '\b' || c == 127){
            if(inp.size() > 0) inp.erase(inp.length()-1);
        }else if(c >= ' ' && c < 127){
            inp += c;
        }
    }while(c != '\r');
    setCursorPossition(0,0);
    PrintA(ESC_CLEAR_LINE);

    return inp;
}

int main(int argc, char *argv[]){
    if(argc != 2 && argc != 3){
        std::cerr << "Usage <./client> <ip> [port (optional)]" << std::endl;
        return 1;
    }

    const char *ip = argv[1];
    const char *port = DEFAULT_PORT;
    if(argc == 3) port = argv[2];

    Connection c(ip, port);

    term_PrepareConsole();
    
    setCursorPossition(0,0);
    writeResponse("Connected to: " + (std::string)ip + ":" + (std::string)port);
    
    while(true){
        GlobalConsoleInfo = term_GetConsoleSystemInfo();
        setCursorPossition(0,0);
        std::string inp;
        std::string resp;
        c >> inp;

        if(inp[1] == '!'){
            if(inp[0] == 'S'){
                RecievedState rs(inp.substr(2));
                refreshScreen(rs);
            }else if(inp[0] == 'R'){
                resp = requestInput(inp.substr(2));
                c << resp;
            }else{
                writeResponse("Invalid request :: " + inp);
            }
        }else{
            writeResponse("Invalid request :: " + inp);
        }
    }

    return 0;
}