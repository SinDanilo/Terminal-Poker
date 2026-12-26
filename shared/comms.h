#ifndef COMMS_H
#define COMMS_H

#include <string>

namespace conv{
    static inline char suiteToInt(std::string suite){
        if(suite == "♠") return '1';
        if(suite == "♥") return '2';
        if(suite == "♦") return '3';
        if(suite == "♣") return '4';
        return 0;
    }
    
    static inline const char *intToSuite(char c){
        if(c == '1') return "♠";
        if(c == '2') return "♥";
        if(c == '3') return "♦";
        if(c == '4') return "♣";
        return (char*)0;
    }
};


#endif /* COMMS_H */