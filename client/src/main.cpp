#include <iostream>
#include "networking.h"
#include "comms.h"

int main(int argc, char *argv[]){
    if(argc != 3){
        std::cerr << "Usage <./client> <ip> [port (optional)]" << std::endl;
        return 1;
    }
    const char *ip = argv[1];
    const char *port = argv[2];

    Connection c(ip, port);

    while(true){
        std::string inp;
        std::string resp;
        c >> inp;

        if(inp[1] == '!'){
            if(inp[0] == 'S'){
                std::cout << inp.substr(2);
            }else if(inp[0] == 'R'){
                std::cout << "Requesting input (" << inp.substr(2) << "): ";
                std::cin >> resp;
                c << resp;
            }else{
                std::cerr << "Invalid request :: " << inp << std::endl;
            }
        }else{
            std::cerr << "Invalid request :: " << inp << std::endl;
        }
    }

    return 0;
}