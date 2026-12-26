#include <iostream>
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

}

static void refreshScreen(std::string inp){
    std::string resp = "";
    setCursorPossition(0,0);
    int start = GlobalConsoleInfo.Rows / 4;

    for(int i = 0; i < GlobalConsoleInfo.Rows; i++){
        resp += ESC_CLEAR_LINE;

        if(i == start){
            for(int j = 0; j < GlobalConsoleInfo.Cols/4; j++){
                resp += " ";
            }
        }else if(i == start + 2){

        }

        if(i != GlobalConsoleInfo.Rows - 1) resp += "\r\n";
    }
    setCursorPossition(0, GlobalConsoleInfo.Rows);
    PrintA(inp.c_str());
}

static std::string requestInput(std::string req){
    std::string inp;
    std::cout << "Requesting input (" << req << "): ";
    //std::cin >> resp;
}

int main(int argc, char *argv[]){
    if(argc != 2 || argc != 3){
        std::cerr << "Usage <./client> <ip> [port (optional)]" << std::endl;
        return 1;
    }
    const char *ip = argv[1];
    const char *port = DEFAULT_PORT;
    if(argc == 3) port = argv[2];

    Connection c(ip, port);

    term_PrepareConsole();    
    
    while(true){
        GlobalConsoleInfo = term_GetConsoleSystemInfo();
        std::string inp;
        std::string resp;
        c >> inp;

        if(inp[1] == '!'){
            if(inp[0] == 'S'){
                //refreshScreen(inp.substr(2));
                RecievedState rs(inp.substr(2));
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