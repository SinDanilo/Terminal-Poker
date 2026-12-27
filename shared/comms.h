#ifndef COMMS_H
#define COMMS_H

#include <string>

static const char *suites[] = {"♠", "♥", "♦", "♣", "?"};

namespace conv{
    static inline char suiteToInt(std::string suite){
        if(suite == "♠") return '1';
        if(suite == "♥") return '2';
        if(suite == "♦") return '3';
        if(suite == "♣") return '4';
        return 0;
    }
    
    static inline const char *intToSuite(char c){
        if(c == '1') return suites[0];
        if(c == '2') return suites[1];
        if(c == '3') return suites[2];
        if(c == '4') return suites[3];
        return suites[4];
    }
};


#endif /* COMMS_H */