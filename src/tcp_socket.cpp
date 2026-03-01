#include "tcp_socket.hpp"
#include <algorithm>
#include <cctype>

TCPSocket::TCPSocket()
{
}

TCPSocket::TCPSocket(SOCKET existing_socket)
{
    socket_.reset(existing_socket);
}

void TCPSocket::create()
{
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == INVALID_SOCKET)
    {
        throw std::runtime_error("Socket creation failed");
    }

    int opt = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        ::close(sock);
        throw std::runtime_error("Setsockopt failed");
    }

    socket_.reset(sock);
    std::cout << "TCP Socket created" << std::endl;
}

int TCPSocket::bindToAnyPort()
{
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = 0;

    if (bind(socket_.get(), reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0)
    {
        throw std::runtime_error("Bind failed");
    }

    return getPort();
}

void TCPSocket::listen(int backlog)
{
    if (::listen(socket_.get(), backlog) < 0)
    {
        throw std::runtime_error("Listen failed");
    }

    std::cout << "Server is listening for connections..." << std::endl;
}

std::pair<TCPSocket, ClientInfo> TCPSocket::accept()
{
    sockaddr_in client_addr{};
    socklen_t client_addr_len = sizeof(client_addr);

    SOCKET client_sock = ::accept(socket_.get(),
                                  reinterpret_cast<sockaddr *>(&client_addr),
                                  &client_addr_len);

    if (client_sock < 0)
    {
        throw std::runtime_error("Accept failed");
    }

    ClientInfo client_info = getClientInfo(client_addr);
    TCPSocket client_tcp_socket(client_sock);

    return {std::move(client_tcp_socket), client_info};
}

int TCPSocket::getPort() const
{
    sockaddr_in addr{};
    socklen_t addr_len = sizeof(addr);

    if (getsockname(socket_.get(), reinterpret_cast<sockaddr *>(&addr), &addr_len) < 0)
    {
        throw std::runtime_error("getsockname failed");
    }

    return ntohs(addr.sin_port);
}

int TCPSocket::sendData(const std::string &message) const
{
    int sent_bytes = send(socket_.get(), message.c_str(), message.length(), 0);

    if (sent_bytes < 0)
    {
        throw std::runtime_error("send failed");
    }

    return sent_bytes;
}

std::string TCPSocket::receiveData() const
{
    char buffer[BUFFER_SIZE];

    int received_bytes = recv(socket_.get(), buffer, BUFFER_SIZE - 1, 0);

    if (received_bytes < 0)
    {
        throw std::runtime_error("recv failed");
    }

    if (received_bytes == 0)
    {
        return "";
    }

    buffer[received_bytes] = '\0';
    return std::string(buffer);
}

void TCPSocket::setSocket(SOCKET s)
{
    socket_.reset(s);
}

void TCPSocket::close()
{
    socket_.reset(INVALID_SOCKET);
}

ClientInfo TCPSocket::getClientInfo(const sockaddr_in &addr)
{
    ClientInfo info;
    info.address = addr;
    info.port = ntohs(addr.sin_port);

    char ip_str[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(addr.sin_addr), ip_str, INET_ADDRSTRLEN);
    info.ip = ip_str;

    return info;
}

void TCPSocket::handleClient(TCPSocket client_socket, ClientInfo client_info)
{
    std::cout << "\n[Child Process " << getpid() << "] handling client ";
    client_info.print();

    try
    {
        while (true)
        {
            std::string message = client_socket.receiveData();

            if (message.empty())
            {
                std::cout << "[Child " << getpid() << "] Client disconnected" << std::endl;
                break;
            }

            std::cout << "[Child " << getpid() << "] Received: " << message << std::endl;
            std::cout << "[Child " << getpid() << "] From: " << client_info.ip << ":" << client_info.port << std::endl;

            std::string response = "ECHO: " + message;
            std::transform(response.begin(), response.end(), response.begin(),
                           [](unsigned char c)
                           { return std::toupper(c); });

            client_socket.sendData(response);

            std::cout << "[Child " << getpid() << "] Response sent" << std::endl;
            std::cout << std::string(50, '-') << std::endl;
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "[Child " << getpid() << "] Error: " << e.what() << std::endl;
    }

    client_socket.close();
    std::cout << "[Child Process " << getpid() << "] exiting" << std::endl;
    exit(0);
}
