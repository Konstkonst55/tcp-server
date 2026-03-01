#ifndef TCP_SOCKET_HPP
#define TCP_SOCKET_HPP

#include "common.hpp"

class TCPSocket
{
private:
    SocketWrapper socket_;

public:
    TCPSocket();
    TCPSocket(SOCKET existing_socket);

    void create();
    int bindToAnyPort();
    void listen(int backlog = BACKLOG);
    std::pair<TCPSocket, ClientInfo> accept();
    int getPort() const;

    int sendData(const std::string &message) const;
    std::string receiveData() const;

    void setSocket(SOCKET s);
    SOCKET get() const { return socket_.get(); }
    void close();

    static ClientInfo getClientInfo(const sockaddr_in &addr);
    static void handleClient(TCPSocket client_socket, ClientInfo client_info);
};

#endif // TCP_SOCKET_HPP
