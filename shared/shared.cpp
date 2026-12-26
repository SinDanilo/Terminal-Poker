#ifndef SHARED_C
#define SHARED_C

#define WINDOWS

#if defined WINDOWS
#include <winsock2.h>
#include <ws2tcpip.h>

#define IS_SOCKET_ERROR(val) (INVALID_SOCKET == (val))
#else
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define IS_SOCKET_ERROR(val) ((val) < 0)
#endif

#include <stdio.h>
#include <string>

typedef struct addrinfo addrinfo;
typedef struct sockaddr_storage sockaddr_storage;
typedef struct sockaddr sockaddr;

#define sockaddrS sockaddr_storage
#define SA sockaddr
#define MAX_LISTEN_COUNT 12

static char terminals[2] = { '$', '&' };
static bool inited = false;

#ifdef WINDOWS
static inline PSTR WIN32_FormatErrorA(DWORD dwError){
    PSTR MessageBuffer;
    FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | 
        FORMAT_MESSAGE_FROM_SYSTEM | 
        FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL, dwError, 0, 
        (PSTR)&MessageBuffer,
        0, NULL
    );

    return MessageBuffer;
}

static inline void print_error(const char *err){
    fprintf(stderr, "%s : %s\n", err, WIN32_FormatErrorA(WSAGetLastError()));
}

int netwInit(){
    WSADATA wsdata;
    if(!inited){
        inited = true;
        int err = WSAStartup(MAKEWORD(2,2), &wsdata);
        if(err != 0){
            fprintf(stderr, "Fatal error: Failed to initialise WINSOCK : %s\n", WIN32_FormatErrorA(err));
            return 1;
        }
    }

    return 0;
}

int netwCleanup(){
    int err = WSACleanup();
    if(err != 0){
        fprintf(stderr, "Fatal error: Failed to cleanup WINSOCK : %s\n", WIN32_FormatErrorA(err));
        return 1;
    }

    return 0;
}

#undef errno
#define errno WSAGetLastError()

#else
#define print_error(err) perror(err)
// #define SOCKET int
#define netwInit() (0)
#define netwCleanup() (0)
#endif

static SOCKET createListeningSocket(const char *Port){
    // int l_count = 0;
    addrinfo hint = {0}, *res;
    int rv;
    SOCKET sockfd = -1;
    
    hint.ai_family = AF_UNSPEC;
    hint.ai_socktype = SOCK_STREAM;
    hint.ai_flags = AI_PASSIVE;

    if((rv = getaddrinfo(NULL, Port, &hint, &res)) < 0){
        fprintf(stderr, "Gai error : (%d)%s\n", rv, gai_strerror(rv));
        return -1;
    }

    addrinfo *p;
    for(p = res; p; p = p->ai_next){
        if(IS_SOCKET_ERROR(sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol))){
            print_error("Socket error");
            continue;
        }

#if defined WINDOWS
        char yes = 1;
        int yeslen = sizeof(yes);
#else
        int yes = 1;
        socklen_t yeslen = sizeof(yes);
#endif
    
        if(setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, yeslen) < 0){
            print_error("Setsockopt error");
            shutdown(sockfd, 0);
            continue;
        }

        if(bind(sockfd, res->ai_addr, res->ai_addrlen) < 0){
            print_error("Bind error");
            shutdown(sockfd, 0);
            continue;
        }

        break;
    }

    freeaddrinfo(res);

    if(p == NULL){
        return -1;
    }

    if(listen(sockfd, MAX_LISTEN_COUNT) < 0){
        print_error("listen error");
        shutdown(sockfd, 0);
        return -1;
    }else{
        return sockfd;
    }
}

static SOCKET establishConnection(const char *ip, const char *port){
    netwInit();
    addrinfo hint = {0}, *res;
    int rv;
    SOCKET sockfd = -1;

    hint.ai_family = AF_UNSPEC;
    hint.ai_socktype = SOCK_STREAM;

    if((rv = getaddrinfo(ip, port, &hint, &res)) < 0){
        fprintf(stderr, "Gai error : (%d)%s\n", rv, gai_strerror(rv));
        return -1;
    }

    addrinfo *p = NULL;
    for(p = res;p != NULL;p = p->ai_next){
        if(IS_SOCKET_ERROR(sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol))){
            print_error("Socket creation error");
            continue;
        }

        if(connect(sockfd, p->ai_addr, p->ai_addrlen) < 0){
            print_error("Connect error");
            shutdown(sockfd, 0);
            continue;
        }

        break;
    }
    freeaddrinfo(res);
    if(p == NULL){
        fprintf(stderr, "No valid connection was made\n");
        return -1;
    }

    return sockfd;
}

static int writen(SOCKET fd, const char *buffer, int len){
    int pos = 0;
    while(len){
        int res = send(fd, buffer + pos, len, 0);
        if(res < 0){
            return len;
        }
        len -= res;
        pos += res;
    }

    if(send(fd, terminals + (len != 0), 1, 0) != 1){
        return -1;
    }

    return 0;
}

static int readn(SOCKET fd, char *buffer, int len){
    int pos = 0;
    while(len){
        int res = recv(fd, buffer + pos, len, 0);
        if(res < 0){
            return len;
        }else if(res == 0){
            return len;
        }
        len -= res;
        pos += res;
    }

    return len;
}

static inline bool readMessage(SOCKET fd, std::string *buffer){
    char temp[256];
    int res;

    do{
        res = recv(fd, temp, 255, 0);
        if(res < 0){
            if (errno == EINTR) continue;
            return false;
        }
        if(res == 0) break;

        temp[res] = 0;
        buffer->append(temp);

        // Maybe need to check the whole thing
        if(temp[res-1] == terminals[0] || 
            temp[res-1] == terminals[1]) break;
    }while(res);
    
    buffer->erase(buffer->length()-1, 1);
    if(temp[res-1] == terminals[0]) return true;
    else return false;
}

static const char *getIpStringFromSockaddr(void *addr, char *destBuffer, size_t bufferSize){
    struct sockaddr_in *sa4;
    struct sockaddr_in6 *sa6;

    struct sockaddr_storage *sa = (sockaddr_storage*)addr;
    void *src;
    switch(sa->ss_family){
        case AF_INET:
            sa4 = (sockaddr_in*)addr;
            src = &(sa4->sin_addr);
            break;
        case AF_INET6:
            sa6 = (sockaddr_in6*)addr;
            src = &(sa6->sin6_addr);
            break;
        default:
            return NULL;
    }

    return inet_ntop(sa->ss_family, src, destBuffer, bufferSize);
}

#endif