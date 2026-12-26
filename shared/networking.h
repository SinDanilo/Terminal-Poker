#ifndef NETWORKING_H
#define NETWORKING_H

#include <string>

#define WINDOWS

#define DEFAULT_PORT "4476"

#ifdef WINDOWS
#define SOCKET unsigned long long int
#else
#define SOCKET int
#endif

class NetworkingException : public std::exception {
private:
    std::string excText;
public:
    NetworkingException(std::string &s);
    const char *what() const noexcept override;
};

class Transmiter;

class Connection{
private:
    const SOCKET fd;
    Connection(SOCKET fd);
public:
    //Connection(); // It has to...
    Connection(const char *ip, const char *port);
    
    bool sendData(const std::string &str) const noexcept;
    bool recieveData(std::string &str) const noexcept;

    friend class Transmiter;
};

// IMPORTANT TODO: Make transmiter block on more than one sockfds...
class Transmiter{
private:
    const char *port;
    SOCKET listen_sockfd;

public:
    Transmiter(const char *port = DEFAULT_PORT);
    ~Transmiter();

    void kill();
    Connection acceptConnection() noexcept;
};

Connection &operator<<(Connection &c, const std::string &s);
Connection &operator>>(Connection &c, std::string &s);

#endif /* NETWORKING_H */
