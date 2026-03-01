#ifndef COMMON_HPP
#define COMMON_HPP

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <cstring>
#include <cctype>
#include <thread>
#include <chrono>
#include <stdexcept>
#include <csignal>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

constexpr int BUFFER_SIZE = 1024;
constexpr int MAX_CLIENTS = 10;
constexpr int BACKLOG = 5;

using SOCKET = int;
constexpr int INVALID_SOCKET = -1;
constexpr int SOCKET_ERROR = -1;

class SocketWrapper
{
private:
    SOCKET sock;

public:
    SocketWrapper() : sock(INVALID_SOCKET) {}

    explicit SocketWrapper(SOCKET s) : sock(s) {}

    ~SocketWrapper()
    {
        if (sock != INVALID_SOCKET)
        {
            close(sock);
            std::cout << "Socket closed" << std::endl;
        }
    }

    SocketWrapper(SocketWrapper &&other) noexcept : sock(other.sock)
    {
        other.sock = INVALID_SOCKET;
    }

    SocketWrapper &operator=(SocketWrapper &&other) noexcept
    {
        if (this != &other)
        {
            if (sock != INVALID_SOCKET)
            {
                close(sock);
            }
            sock = other.sock;
            other.sock = INVALID_SOCKET;
        }

        return *this;
    }

    SocketWrapper(const SocketWrapper &) = delete;
    SocketWrapper &operator=(const SocketWrapper &) = delete;

    SOCKET get() const { return sock; }

    void reset(SOCKET s = INVALID_SOCKET)
    {
        if (sock != INVALID_SOCKET)
        {
            close(sock);
        }

        sock = s;
    }

    operator SOCKET() const { return sock; }

    bool is_valid() const { return sock != INVALID_SOCKET; }
};

struct ClientInfo
{
    sockaddr_in address;
    std::string ip;
    int port;

    void print() const
    {
        std::cout << "Client IP: " << ip << ", Port: " << port << std::endl;
    }
};

#endif // COMMON_HPP
