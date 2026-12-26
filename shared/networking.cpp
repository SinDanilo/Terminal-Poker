#define WINDOWS

#include "shared.cpp"
#include "networking.h"

Transmiter::Transmiter(const char *port) : port(port){
    netwInit();
    this->listen_sockfd = createListeningSocket(this->port);
}

Transmiter::~Transmiter(){
    this->kill();
}

void Transmiter::kill(){
    shutdown(this->listen_sockfd, 0);
    this->port = NULL;
    this->listen_sockfd = -1;
}

bool Connection::sendData(const std::string &str) const noexcept{
    const char *c = const_cast<char*>(str.c_str());
    int len = str.length();
    if(writen(this->fd, c, len)){
        return false;
    }

    return true;
}

bool Connection::recieveData(std::string &str) const noexcept{
    str.erase();
    return readMessage(this->fd, &str);
}

Connection::Connection(SOCKET fd) : fd(fd){}

//Connection::Connection() : fd(-1){}

Connection::Connection(const char *ip, const char *port)
: fd(establishConnection(ip, port)){}

Connection Transmiter::acceptConnection() noexcept{
    sockaddr_storage adr;
    socklen_t addrlen = sizeof(adr);
    SOCKET newfd = accept(this->listen_sockfd, (sockaddr*)&adr, &addrlen);

    if(IS_SOCKET_ERROR(newfd)){
        print_error("Accept fault");
        return Connection(newfd);
    }else{
        char ipBuffer[INET6_ADDRSTRLEN];
        printf("New connection from %s on socket %d\n",
            getIpStringFromSockaddr((SA*)&adr, ipBuffer, INET6_ADDRSTRLEN),
            newfd
        );
    }

    return Connection(newfd);
}

NetworkingException::NetworkingException(std::string &s){
    this->excText = s;
}

const char *NetworkingException::what() const noexcept{
    return this->excText.c_str();
}

Connection &operator<<(Connection &c, const std::string &s){
    if(!c.sendData(s)){
        std::string s = "Incomplete data transmition";
        throw NetworkingException(s);
    }

    return c;
}

Connection &operator>>(Connection &c, std::string &s){
    if(!c.recieveData(s)){
        std::string s = "Incomplete or invalid transmition";
        throw NetworkingException(s);
    }

    return c;
}